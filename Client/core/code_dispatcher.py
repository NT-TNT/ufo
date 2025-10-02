#!/usr/bin/env python3
# Author: Diego Garcia Iglesias (dgarcia - TNT)
from core import constants
from typing import List
import random, os


# TODO: This code works only for 64-bit systems, 32-bit systems have been not tested.
#       but they should work too. Compatibility needs to be tested (and implemented)

# TODO: Data structures have changed. And they will probably change more while the core
#       is developed. This class should be fixed once the core is totally developed

class CodeDispatcher:
	'''
	This class is an upper abstraction of the ImplantOrchestrator and, in reality, it's kinda a part of it.

	The CodeDispatcher class simplifies sending operations and receiving responses by formatting the packets
	and performing the required safety checks.

	Operations are parts of a command, like reading/writing memory and calling functions.

	This class MUST be created only once. The reason behind this is that it manages the global queue
	for every operation, and having 2 or more instances makes the synchronization a whole mess.

	This class is only used by the Module API Framework of the implant
	'''
	def __init__(self, implant_pipe, is_x64: bool):
		'''
		Class builder. Sets up the abstraction layer and prepares everything.
		'''
		# Open a connection to the named pipe
		self.__implant_pipe = implant_pipe

		# Architecture of the implant
		self.__is_x64 = is_x64



	def close_connection(self):
		self.__implant_pipe.close()


	def __send_packet(self, operation_request: bytes, action: int):
		'''
		This function tells the ImplantOrchestrator to send to an implant an operation
		The operation is a request packet. It expects to receive a response packet
		
		:param operation_request: Request packet that contains an operation
		:param action: Desired action to perform: Read/Write memory or function execution

		:return: Response packet of the operation (IT MAY BE NULL IF CONNECTION IS DROPPED)
		'''
		# Packet is initialized
		packet = b''

		# Add verification ID
		packet += b'\0'*4 #constants.VERIFICATION_ID_REQUEST.to_bytes(4, byteorder='little')

		# Add action code
		packet += action.to_bytes(4, byteorder='little')

		# Add the Operation Request data
		packet += operation_request

		# Send the request and receive the response
		self.__implant_pipe.write(packet)
		response = self.__implant_pipe.read()

		verification_id_response = response[0:4]
		action                   = response[4:8]

		# Response without headers
		return response[8:]


	def call_function(self, function_hash: int, arg_list: List[int]) -> int:
		'''
		This function enqueues an operation that instructs the implant to
		execute an API call.

		:param function_hash: Hash of the function
		:param arg_list: List of arguments passed to the function

		:return: Returned value of the function
		'''

		# In x64 systems, the following fields have an 8 byte length
		# In x86 systems, the following fields have an 4 byte length
		field_length = 8 if self.__is_x64 else 4

		# Number of arguments
		number_of_extended_args = len(arg_list) - 4
		if number_of_extended_args < 0:
			number_of_extended_args = 0

		# Fill the packet with the required data for the proper execution
		packet = b''
		packet += number_of_extended_args.to_bytes(field_length, byteorder='little')
		packet += function_hash.to_bytes(field_length, byteorder='little')

		# Fill the packet with the arguments
		for arg in arg_list:
			if type(arg) == bytes:
				packet += b'\0' * (8 - len(arg))
				packet += arg
			elif type(arg) == int:
				packet += arg.to_bytes(field_length, byteorder='little')
			'''
			else:
				raise InvalidArgumentTypeException
			'''

		# Send the packet
		# TODO: ADD THE CHECK IF FUNCTION MUST BE RESOLVED
		output = self.__send_packet(packet, constants.EXECUTE_ACTION_CODE)

		# If the call could not be performed, return a None as an error
		if not output:
			return None

		# Return the returned call value
		returned_value   = output[           0 : field_length]
		function_address = output[field_length : field_length * 2]
		return int.from_bytes(returned_value, 'little')#, int.from_bytes(function_address, 'little')
		

	def __internal_read_memory(self, address: int, length: int) -> bytes:
		'''
		This function enqueues an operation that instructs the implant to
		read bytes to a memory region.

		:param address: Address of the memory region to read
		:param length: Number of bytes to read

		:return: Retrieved bytes in the read operation
		'''
		# In x64 systems, the following fields have an 8 byte length
		# In x86 systems, the following fields have an 4 byte length
		field_length = 8 if self.__is_x64 else 4

		# Number of arguments MUST NOT be less than 0 or greater than 11
		if length < 0:
			return None

		# Fill the packet with the required data for the proper execution
		packet = b''
		packet += address.to_bytes(field_length, byteorder='little') 
		packet += length.to_bytes(field_length, byteorder='little')

		output = self.__send_packet(packet, constants.READ_ACTION_CODE)

		# If the read could not be performed, return a None as an error
		if not output:
			return None

		# Return the readen memory
		return output[-length:] # TODO: Check if this is OK


	def read_memory(self, address: int, length: int) -> bytes:
		max_buffer_size = constants.IO_TRANSPORT_BUFFER_SIZE - 8 - (16 if self.__is_x64 else 8)
		output = b''

		for address_offset in range(address, address + length, max_buffer_size):
			if max_buffer_size < (address + length) - address_offset:
				chunk_size = max_buffer_size
			else:
				chunk_size = (address + length) - address_offset

			output += self.__internal_read_memory(address_offset, chunk_size)

		return output


	def __internal_write_memory(self, address: int, data: bytes):
		'''
		This function enqueues an operation that instructs the implant to
		write bytes to a memory region.

		:param address: Address of the memory region to read
		:param data: Bytes to write in the memory region
		'''
		# In x64 systems, the following fields have an 8 byte length
		# In x86 systems, the following fields have an 4 byte length
		field_length = 8 if self.__is_x64 else 4

		# Fill the packet with the required data for the proper execution
		packet = b''
		packet += address.to_bytes(field_length, byteorder='little')
		packet += len(data).to_bytes(field_length, byteorder='little')
		packet += data

		output = self.__send_packet(packet, constants.WRITE_ACTION_CODE)

		# If the write could not be performed, return a False as an error
		if not output:
			return False
		
		# Return a True showing that the write operation was successful
		return True


	def write_memory(self, address: int, data: bytes):
		max_buffer_size = constants.IO_TRANSPORT_BUFFER_SIZE - 8 - (16 if self.__is_x64 else 8)
		length = len(data)
		output = True

		for address_offset in range(0, length, max_buffer_size):
			if max_buffer_size < length - address_offset:
				chunk_size = max_buffer_size
			else:
				chunk_size = length - address_offset

			output = self.__internal_write_memory(address + address_offset, data[address_offset : address_offset + chunk_size])

		return output
# TODO: Add disconnect, method