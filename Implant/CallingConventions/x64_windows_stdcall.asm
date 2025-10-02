; Author: Diego Garcia Iglesias (dgarcia - TNT) 
_TEXT SEGMENT

; Definition of the FUNCTION_DATA_PKG struct
FUNCTION_DATA_PKG STRUCT
	NumberOfArgs DQ 1
	Function DQ 1
	Arg1 DQ 1
	Arg2 DQ 1
	Arg3 DQ 1
	Arg4 DQ 1
FUNCTION_DATA_PKG ENDS

; Init of the PROXY_EXECUTE function
PUBLIC PROXY_EXECUTE
PROXY_EXECUTE PROC
	; RCX = FUNCTION_DATA_PKG pointer
	; RBX registry gets the pointer of the struct
	; RCX will be used as a counter for the _PREPARE_EXTENDED_ARGS_LOOP
	mov rbx, rcx
	mov rcx, [rbx].FUNCTION_DATA_PKG.NumberOfArgs ; Store NumberOfArgsCounter in RCX

_PREPARE_EXTENDED_ARGS_LOOP:     ; This routine adds the extended arguments in reverse order. From the last to the first
	; RDX will point to the argument to store in the STACK
	; RBX will point to the data structure containing everything
	test rcx, rcx
	jz   _PREPARE_ARGS                            ; If NumberOfArgs counter is 0, there is no more args to introduce. Execute the syscall
	mov  rdx, [rbx + 28h + rcx*8]                 ; The argument to select. They start being stored at offset 0x30
	mov  [rsp + 20h + rcx*8], rdx                 ; The first extended args will be located at rsp + 0x28. The rest of them to 0x30, 0x38, etc...
	dec  rcx                                      ; decrement the NumberOfArgs counter
	jmp _PREPARE_EXTENDED_ARGS_LOOP               ; Jump again to the arg loop

_PREPARE_ARGS:
	; Setup of FUNCTION_DATA_PKG the arguments
	mov rcx, [rbx].FUNCTION_DATA_PKG.Arg1         ; Setup of the arguments
	mov rdx, [rbx].FUNCTION_DATA_PKG.Arg2
	mov r8,  [rbx].FUNCTION_DATA_PKG.Arg3
	mov r9,  [rbx].FUNCTION_DATA_PKG.Arg4

	; Jump to the proxified function
	_EXECUTE:
	jmp [rbx].FUNCTION_DATA_PKG.Function
PROXY_EXECUTE ENDP

_TEXT ENDS

END