#!/usr/bin/env python3
# Author: Diego Garcia Iglesias (dgarcia - TNT)
from core import utils

DNS_RECORD_SIZE = 24

def init(code_dispatcher):
	more_records = True

	utils.load_library(code_dispatcher, 'dnsapi.dll')

	# Allocate a buffer to store the pointer of the DNS Cache DataTable
	dns_record_ptr = utils.malloc(code_dispatcher, DNS_RECORD_SIZE)
	if dns_record_ptr == 0:
		return

	# Obtain the DNS Cache DataTable
	code_dispatcher.call_function(0x58E16185, [dns_record_ptr]) # dnsapi.DnsGetCacheDataTable
	
	# Free the buffer containing the pointer to the DNS Cache DataTable
	removable_ptr = dns_record_ptr
	dns_record_ptr = int.from_bytes(code_dispatcher.read_memory(removable_ptr, 8), 'little')
	utils.free(code_dispatcher, removable_ptr)

	# Store the address of the first record of the DNS Cache DataTable
	first_dns_record_ptr = 	dns_record_ptr

	# Obtain all DNS Records
	while more_records:
		dns_record      = code_dispatcher.read_memory(dns_record_ptr, DNS_RECORD_SIZE)
		next_entry_ptr  = int.from_bytes(dns_record[0:8]  , 'little')
		record_name_ptr = int.from_bytes(dns_record[8:16] , 'little')
		record_type     = int.from_bytes(dns_record[16:18], 'little')
		data_length     = int.from_bytes(dns_record[18:20], 'little')
		record_flags    = int.from_bytes(dns_record[20:24], 'little')
		
		# Obtain the length of the DNS Record Name
		record_name_len = utils.wcslen(code_dispatcher, record_name_ptr)
		#record_name_len = int.from_bytes(record_name_len, 'little')

		# Read it from memory and print it with its DNS Record Type
		dns_name = code_dispatcher.read_memory(record_name_ptr, record_name_len * 2)

		record_type_str = '?'

		if record_type == 1:
			record_type_str = 'A'

		elif record_type == 2:
			record_type_str = 'NS'

		elif record_type == 5:
			record_type_str = 'CNAME'

		elif record_type == 6:
			record_type_str = 'SOA'

		elif record_type == 12:
			record_type_str = 'PTR'

		elif record_type == 15:
			record_type_str = 'MX'

		elif record_type == 16:
			record_type_str = 'TXT'

		elif record_type == 28:
			record_type_str = 'AAAA'

		elif record_type == 33:
			record_type_str = 'SRV'

		elif record_type == 255:
			record_type_str = '*'

		print(f'{record_type_str}: {dns_name.decode("utf-16")}')

		# If there's not more DNS Records, exit the loop
		if next_entry_ptr == 0:
			more_records = False

		# Else, continue obtaining the rest of DNS Records
		else:
			dns_record_ptr = next_entry_ptr

	# Free the DNS Cache DataTable
	code_dispatcher.call_function(0x297F0E5C, [first_dns_record_ptr]) # dnsapi.DnsRecordListFree