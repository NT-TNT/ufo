#!/usr/bin/env python3
# Author: Diego Garcia Iglesias (dgarcia - TNT)
from core import utils

def init(code_dispatcher, title: str, message: str):
	utils.load_library(code_dispatcher, 'user32.dll')

	# Allocate space for the Title and Message to display in the MessageBox
	# Then, write those buffers
	# Then call MessageBoxA
	# Then free those buffers
	title   = title.encode()   + b'\0'
	message = message.encode() + b'\0'

	title_ptr   = utils.malloc(code_dispatcher, len(title))
	message_ptr = utils.malloc(code_dispatcher, len(message))

	code_dispatcher.write_memory(message_ptr, message)
	code_dispatcher.write_memory(title_ptr, title)

	code_dispatcher.call_function(0x07568345, [0, message_ptr, title_ptr, 0]) # user32.MessageBoxA
	
	utils.free(code_dispatcher, message_ptr)
	utils.free(code_dispatcher, title_ptr)

