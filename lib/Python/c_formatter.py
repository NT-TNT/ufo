#!/usr/bin/env python3
# Author: Diego Garcia Iglesias (dgarcia - TNT) 
import sys

if len(sys.argv) != 2:
	print(f'How to use: python3 {sys.argv[0]} shellcode.bin')
	exit()

raw_shellcode       = open(sys.argv[1], 'rb').read()
formatted_shellcode = ', '.join(hex(b) for b in list(raw_shellcode))


print('''// Author: Diego Garcia Iglesias (dgarcia - TNT)
#pragma code_seg(".text")

__declspec(allocate(".text"))
unsigned char shellcode[] = { ''' + formatted_shellcode + ''' };

typedef void(__stdcall* SHELLCODE)();
void main()
{
	((SHELLCODE) &shellcode)();
}
''')