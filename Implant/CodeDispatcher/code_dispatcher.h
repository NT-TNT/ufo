// Author: Diego Garcia Iglesias (dgarcia - TNT) 
#pragma once

#define READ_OPERATION_CODE         0x523E5C3A
#define WRITE_OPERATION_CODE        0x94D54BA3
#define GETPROCADDR_OPERATION_CODE  0xE59F00D3


typedef struct _PROTODATA
{
	// Used to check if the packet belongs to the agent or if the packet was encrypted with the right key
	unsigned long VerificationId;

	// Action (Read, Write, Proxy Execute, Reconnect, Disconnect)
	unsigned long Action;

	// Packet
	unsigned char Packet[0];
} PROTODATA, * PPROTODATA;


typedef struct _READ_WRITE_OPERATION
{
	// Address to read / write
	unsigned char* Address;

	// Length of data to read / write
	SIZE_T         Length;

	// Buffer where the data to read is stored (Used to avoid malloc usage) / Buffer to write
	unsigned char  Data[0];
} READ_WRITE_OPERATION, * PREAD_WRITE_OPERATION;


typedef struct _EXECUTE_OPERATION
{
	void* NumberOfArgs; // IN: Contains number of arguments / OUT: Contains the function returned output
	void* Function;     // IN: Contain function hash / OUT: Contains function address
} EXECUTE_OPERATION, * PEXECUTE_OPERATION;


void CodeDispatcher(
	/*IN OUT*/ PPROTODATA pBuffer,
	/*IN OUT*/ SIZE_T*    pszBufferSize
);