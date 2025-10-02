// Author: Diego Garcia Iglesias (dgarcia - TNT) 
#pragma once

#include "../constants.h"
#include "../windows_definitions.h"


// Microsoft function hashes
#define LocalAlloc_Hash          0x528176EE
#define LocalFree_Hash           0xEA61FCB1
#define CreateNamedPipeA_Hash    0xD4DF7045
#define ConnectNamedPipe_Hash    0xE27D6F28
#define DisconnectNamedPipe_Hash 0xFCDDFAC0
#define ReadFile_Hash            0xBB5F9EAD
#define WriteFile_Hash           0x5BAE572D
#define CloseHandle_Hash         0x528796C6

#define LoadLibraryA_Hash                 0x0726774C

#define AddMandatoryAce_Hash              0x36A12538
#define AllocateAndInitializeSid_Hash     0x2EABDC18
#define FreeSid_Hash                      0x0D7F7064
#define InitializeAcl_Hash                0xEFF0C2AC
#define InitializeSecurityDescriptor_Hash 0xFE8A15A6
#define SetEntriesInAclW_Hash             0x553155D2
#define SetSecurityDescriptorDacl_Hash    0xE0A397A3
#define SetSecurityDescriptorSacl_Hash    0xE0A487A3

// Microsoft functions
typedef void* (__stdcall* P_LocalAlloc)(
	unsigned int uFlags,
	SIZE_T       uBytes
	);

typedef void* (__stdcall* P_LocalFree)(
	void* hMem
	);

typedef void* (__stdcall* P_CreateNamedPipeA)(
	unsigned char*        lpName,
	unsigned long         dwOpenMode,
	unsigned long         dwPipeMode,
	unsigned long         nMaxInstances,
	unsigned long         nOutBufferSize,
	unsigned long         nInBufferSize,
	unsigned long         nDefaultTimeOut,
	PSECURITY_ATTRIBUTES lpSecurityAttributes
);

typedef BOOL(__stdcall* P_ConnectNamedPipe)(
	void*        hNamedPipe,
	LPOVERLAPPED lpOverlapped
);

typedef BOOL(__stdcall* P_DisconnectNamedPipe)(
	void* hNamedPipe
);

typedef BOOL (__stdcall* P_WriteFile)(
	void*          hFile,
	void*          lpBuffer,
	unsigned long  nNumberOfBytesToWrite,
	unsigned long* lpNumberOfBytesWritten,
	LPOVERLAPPED   lpOverlapped
);

typedef BOOL (__stdcall* P_ReadFile)(
	void*          hFile,
	void*          lpBuffer,
	unsigned long  nNumberOfBytesToRead,
	unsigned long* lpNumberOfBytesRead,
	LPOVERLAPPED   lpOverlapped
);

typedef BOOL(__stdcall* P_CloseHandle)(
	void* hObject
);

typedef BOOL (__stdcall* P_AddMandatoryAce)(
	PACL  pAcl,
	unsigned long dwAceRevision,
	unsigned long AceFlags,
	unsigned long MandatoryPolicy,
	PSID  pLabelSid
);

typedef BOOL (__stdcall* P_AllocateAndInitializeSid)(
	PSID_IDENTIFIER_AUTHORITY pIdentifierAuthority,
	unsigned char             nSubAuthorityCount,
	unsigned long             nSubAuthority0,
	unsigned long             nSubAuthority1,
	unsigned long             nSubAuthority2,
	unsigned long             nSubAuthority3,
	unsigned long             nSubAuthority4,
	unsigned long             nSubAuthority5,
	unsigned long             nSubAuthority6,
	unsigned long             nSubAuthority7,
	PSID*                     pSid
);

typedef void* (__stdcall* P_FreeSid)(
	PSID pSid
);

typedef BOOL (__stdcall* P_InitializeAcl)(
	PACL          pAcl,
	unsigned long nAclLength,
	unsigned long dwAclRevision
);

typedef BOOL (__stdcall* P_InitializeSecurityDescriptor)(
	PSECURITY_DESCRIPTOR pSecurityDescriptor,
	unsigned long        dwRevision
);

typedef unsigned long (__stdcall* P_SetEntriesInAclW)(
	unsigned long      cCountOfExplicitEntries,
	PEXPLICIT_ACCESS_W pListOfExplicitEntries,
	PACL               OldAcl,
	PACL*              NewAcl
);

typedef BOOL (__stdcall* P_SetSecurityDescriptorDacl)(
	PSECURITY_DESCRIPTOR pSecurityDescriptor,
	BOOL                 bDaclPresent,
	PACL                 pDacl,
	BOOL                 bDaclDefaulted
);

typedef BOOL (__stdcall* P_SetSecurityDescriptorSacl)(
	PSECURITY_DESCRIPTOR pSecurityDescriptor,
	BOOL                 bSaclPresent,
	PACL                 pSacl,
	BOOL                 bSaclDefaulted
);

typedef void* (__stdcall* P_LoadLibraryA)(
	unsigned char* lpLibFileName
);

//////////////////////// PARSED AGENT PROFILE ////////////////////////

// This structure holds each entry of the Host Linked List
typedef struct _RAW_IMPLANT_PROFILE
{
	unsigned char XorKey;
	unsigned char NamedPipeSize;
	unsigned char NamedPipe[0];
} RAW_IMPLANT_PROFILE, * PRAW_IMPLANT_PROFILE;

typedef struct _AGENT_PROFILE
{
	void* NamedPipeHandle;

	// Operating system API pointermap used by the implant
	P_LocalAlloc          LocalAlloc;
	P_LocalFree           LocalFree;
	P_CreateNamedPipeA    CreateNamedPipeA;
	P_ConnectNamedPipe    ConnectNamedPipe;
	P_DisconnectNamedPipe DisconnectNamedPipe;
	P_ReadFile            ReadFile;
	P_WriteFile           WriteFile;
	P_CloseHandle         CloseHandle;

	// Functions required to create a remotely read/writable named pipe by anonymous sessions
	P_AddMandatoryAce              AddMandatoryAce;
	P_AllocateAndInitializeSid     AllocateAndInitializeSid;
	P_FreeSid                      FreeSid;
	P_InitializeAcl                InitializeAcl;
	P_InitializeSecurityDescriptor InitializeSecurityDescriptor;
	P_SetEntriesInAclW             SetEntriesInAclW;
	P_SetSecurityDescriptorDacl    SetSecurityDescriptorDacl;
	P_SetSecurityDescriptorSacl    SetSecurityDescriptorSacl;

	unsigned char NamedPipe[0];
} AGENT_PROFILE, * PAGENT_PROFILE;

//////////////////////////////////////////////////////////////////////



void FreeAgentProfile(PAGENT_PROFILE pAgentProfile);
PAGENT_PROFILE ObtainAgentProfile();