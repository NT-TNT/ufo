#!/usr/bin/env python3
# Author: Diego Garcia Iglesias (dgarcia - TNT)
SHIFT = 13

def __rotr32(value: int, shift: int):
	part_1 = value >> shift

	part_2  = value << (32 - shift)
	part_2 %= 0x100000000

	return part_1 | part_2


def __get_string_hash(name: str, shift: int):
	out_hash = 0

	for char in list(name):
		out_hash  = __rotr32(out_hash, shift) 

		out_hash += char
		out_hash %= 0x100000000

	return out_hash


def get_function_hash(dll_name: str, function_name: str):
	dll_name      = dll_name.upper().encode('utf-16')[2:] + b'\0\0'
	function_name = function_name.encode() + b'\0'

	dll_hash      = __get_string_hash(dll_name     , SHIFT)
	function_hash = __get_string_hash(function_name, SHIFT)

	return (dll_hash + function_hash) % 0x100000000

