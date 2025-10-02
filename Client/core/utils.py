#!/usr/bin/env python3
# Author: Diego Garcia Iglesias (dgarcia - TNT)


# Heap handling
LMEM_ZEROINIT = 0x0040
def calloc(code_dispatcher, size: int) -> int:
	return code_dispatcher.call_function(0x528176EE, [LMEM_ZEROINIT, size]) # kernel32.LocalAlloc 

def malloc(code_dispatcher, size: int) -> int:
	return code_dispatcher.call_function(0x528176EE, [0, size]) # kernel32.LocalAlloc 

def free(code_dispatcher, ptr: int) -> int:
	return code_dispatcher.call_function(0xEA61FCB1, [ptr]) # kernel32.LocalFree


# Error handling
def get_last_error(code_dispatcher) -> int:
	return code_dispatcher.call_function(0x5DE2C5AA, []) # kernel32.GetLastError


# Dynamic library handling
def load_library(code_dispatcher, dll_name: str) -> int:
	'''
	This function loads a library into the victim process using LoadLibraryA
	'''
	# Append a NULL byte terminator to the DLL name before allocating a buffer for it
	dll_name = dll_name.encode() + b'\0'

	dll_name_ptr = malloc(code_dispatcher, len(dll_name))
	
	# If the DLL name buffer could not be allocated
	if dll_name_ptr == 0:
		return 0 # Throw exception

	# Write the DLL name in its buffer
	code_dispatcher.write_memory(dll_name_ptr, dll_name)

	# Load the DLL
	hmodule = code_dispatcher.call_function(0x0726774C, [dll_name_ptr]) # kernel32.LoadLibraryA 
	
	# Free the DLL name buffer
	free(code_dispatcher, dll_name_ptr)

	# Return the HMODULE. This will be 0 if the DLL could not be loaded
	return hmodule


# String handling
def wcslen(code_dispatcher, wstr_ptr: int) -> int:
	return code_dispatcher.call_function(0x9BED60C1, [wstr_ptr]) # ntdll.wcslen

def strlen(code_dispatcher, wstr_ptr: int) -> int:
	return code_dispatcher.call_function(0x1BDD50C9, [wstr_ptr]) # ntdll.strlen
