// This compiles to a ROR instruction
// This is needed because _lrotr() is an external reference
// Also, there is not a consistent compiler intrinsic to accomplish this across all three platforms.
#define ROTR32(value, shift)	(((unsigned int) value >> (unsigned char) shift) | ((unsigned int) value << (32 - (unsigned char) shift)))

////// COMMON WINDOWS
#define NULL ((void *)0)
#if defined(_WIN64)
#define SIZE_T  unsigned long long
#else
#define SIZE_T  unsigned long
#endif

typedef struct _UNICODE_STRING {
	unsigned short Length;
	unsigned short MaximumLength;
	unsigned short* Buffer; // PWSTR
} UNICODE_STRING;
////// COMMON WINDOWS

typedef struct _LIST_ENTRY {
	struct _LIST_ENTRY* Flink;
	struct _LIST_ENTRY* Blink;
} LIST_ENTRY, * PLIST_ENTRY;// , * RESTRICTED_POINTER PRLIST_ENTRY;


typedef struct _PEB_LDR_DATA {
	unsigned char Reserved1[8];
	void* Reserved2[3];
	LIST_ENTRY InMemoryOrderModuleList;
} PEB_LDR_DATA, * PPEB_LDR_DATA;


typedef struct _RTL_USER_PROCESS_PARAMETERS {
	unsigned char Reserved1[16];
	void* Reserved2[10];
	UNICODE_STRING ImagePathName;
	UNICODE_STRING CommandLine;
} RTL_USER_PROCESS_PARAMETERS, * PRTL_USER_PROCESS_PARAMETERS;

typedef void(__stdcall* PPS_POST_PROCESS_INIT_ROUTINE) (void);

typedef struct _PEB {
	unsigned char Reserved1[2];
	unsigned char BeingDebugged;
	unsigned char Reserved2[1];
	void* Reserved3[2];
	PPEB_LDR_DATA Ldr;
	PRTL_USER_PROCESS_PARAMETERS ProcessParameters;
	void* Reserved4[3];
	void* AtlThunkSListPtr;
	void* Reserved5;
	unsigned long Reserved6;
	void* Reserved7;
	unsigned long Reserved8;
	unsigned long AtlThunkSListPtr32;
	void* Reserved9[45];
	unsigned char Reserved10[96];
	PPS_POST_PROCESS_INIT_ROUTINE PostProcessInitRoutine;
	unsigned char Reserved11[128];
	void* Reserved12[1];
	unsigned long SessionId;
} PEB, * PPEB;



// Redefine PEB structures. The structure definitions in winternl.h are incomplete.
typedef struct _MY_PEB_LDR_DATA {
	unsigned long Length;
	int           Initialized;
	void* SsHandle;
	LIST_ENTRY InLoadOrderModuleList;
	LIST_ENTRY InMemoryOrderModuleList;
	LIST_ENTRY InInitializationOrderModuleList;
} MY_PEB_LDR_DATA, * PMY_PEB_LDR_DATA;

typedef struct _MY_LDR_DATA_TABLE_ENTRY
{
	LIST_ENTRY InLoadOrderLinks;
	LIST_ENTRY InMemoryOrderLinks;
	LIST_ENTRY InInitializationOrderLinks;
	void* DllBase;
	void* EntryPoint;
	unsigned long  SizeOfImage;
	UNICODE_STRING FullDllName;
	UNICODE_STRING BaseDllName;
} MY_LDR_DATA_TABLE_ENTRY, * PMY_LDR_DATA_TABLE_ENTRY;







typedef struct _IMAGE_DATA_DIRECTORY {
	unsigned int   VirtualAddress;
	unsigned int   Size;
} IMAGE_DATA_DIRECTORY, * PIMAGE_DATA_DIRECTORY;

#define IMAGE_NUMBEROF_DIRECTORY_ENTRIES    16

typedef struct _IMAGE_OPTIONAL_HEADER {
	//
	// Standard fields.
	//

	unsigned short    Magic;
	unsigned char     MajorLinkerVersion;
	unsigned char     MinorLinkerVersion;
	unsigned int      SizeOfCode;
	unsigned int      SizeOfInitializedData;
	unsigned int      SizeOfUninitializedData;
	unsigned int      AddressOfEntryPoint;
	unsigned int      BaseOfCode;
	unsigned int      BaseOfData;

	//
	// NT additional fields.
	//

	unsigned int      ImageBase;
	unsigned int      SectionAlignment;
	unsigned int      FileAlignment;
	unsigned short    MajorOperatingSystemVersion;
	unsigned short    MinorOperatingSystemVersion;
	unsigned short    MajorImageVersion;
	unsigned short    MinorImageVersion;
	unsigned short    MajorSubsystemVersion;
	unsigned short    MinorSubsystemVersion;
	unsigned int      Win32VersionValue;
	unsigned int      SizeOfImage;
	unsigned int      SizeOfHeaders;
	unsigned int      CheckSum;
	unsigned short    Subsystem;
	unsigned short    DllCharacteristics;
	unsigned int      SizeOfStackReserve;
	unsigned int      SizeOfStackCommit;
	unsigned int      SizeOfHeapReserve;
	unsigned int      SizeOfHeapCommit;
	unsigned int      LoaderFlags;
	unsigned int      NumberOfRvaAndSizes;
	IMAGE_DATA_DIRECTORY DataDirectory[IMAGE_NUMBEROF_DIRECTORY_ENTRIES];
} IMAGE_OPTIONAL_HEADER32, * PIMAGE_OPTIONAL_HEADER32;

typedef struct _IMAGE_OPTIONAL_HEADER64 {
	unsigned short        Magic;
	unsigned char         MajorLinkerVersion;
	unsigned char         MinorLinkerVersion;
	unsigned int          SizeOfCode;
	unsigned int          SizeOfInitializedData;
	unsigned int          SizeOfUninitializedData;
	unsigned int          AddressOfEntryPoint;
	unsigned int          BaseOfCode;
	unsigned long long    ImageBase;
	unsigned int          SectionAlignment;
	unsigned int          FileAlignment;
	unsigned short        MajorOperatingSystemVersion;
	unsigned short        MinorOperatingSystemVersion;
	unsigned short        MajorImageVersion;
	unsigned short        MinorImageVersion;
	unsigned short        MajorSubsystemVersion;
	unsigned short        MinorSubsystemVersion;
	unsigned int          Win32VersionValue;
	unsigned int          SizeOfImage;
	unsigned int          SizeOfHeaders;
	unsigned int          CheckSum;
	unsigned short        Subsystem;
	unsigned short        DllCharacteristics;
	unsigned long long    SizeOfStackReserve;
	unsigned long long    SizeOfStackCommit;
	unsigned long long    SizeOfHeapReserve;
	unsigned long long    SizeOfHeapCommit;
	unsigned int          LoaderFlags;
	unsigned int          NumberOfRvaAndSizes;
	IMAGE_DATA_DIRECTORY DataDirectory[IMAGE_NUMBEROF_DIRECTORY_ENTRIES];
} IMAGE_OPTIONAL_HEADER64, * PIMAGE_OPTIONAL_HEADER64;


typedef struct _IMAGE_FILE_HEADER {
	unsigned short    Machine;
	unsigned short    NumberOfSections;
	unsigned int      TimeDateStamp;
	unsigned int      PointerToSymbolTable;
	unsigned int      NumberOfSymbols;
	unsigned short    SizeOfOptionalHeader;
	unsigned short    Characteristics;
} IMAGE_FILE_HEADER, * PIMAGE_FILE_HEADER;

typedef struct _IMAGE_NT_HEADERS {
	unsigned int Signature;
	IMAGE_FILE_HEADER FileHeader;
	IMAGE_OPTIONAL_HEADER32 OptionalHeader;
} IMAGE_NT_HEADERS32, * PIMAGE_NT_HEADERS32;

typedef struct _IMAGE_NT_HEADERS64 {
	unsigned int Signature;
	IMAGE_FILE_HEADER FileHeader;
	IMAGE_OPTIONAL_HEADER64 OptionalHeader;
} IMAGE_NT_HEADERS64, * PIMAGE_NT_HEADERS64;

#ifdef _WIN64
typedef IMAGE_NT_HEADERS64                  IMAGE_NT_HEADERS;
typedef PIMAGE_NT_HEADERS64                 PIMAGE_NT_HEADERS;
#else
typedef IMAGE_NT_HEADERS32                  IMAGE_NT_HEADERS;
typedef PIMAGE_NT_HEADERS32                 PIMAGE_NT_HEADERS;
#endif





typedef struct _IMAGE_DOS_HEADER {      // DOS .EXE header
	unsigned short   e_magic;                     // Magic number
	unsigned short   e_cblp;                      // Bytes on last page of file
	unsigned short   e_cp;                        // Pages in file
	unsigned short   e_crlc;                      // Relocations
	unsigned short   e_cparhdr;                   // Size of header in paragraphs
	unsigned short   e_minalloc;                  // Minimum extra paragraphs needed
	unsigned short   e_maxalloc;                  // Maximum extra paragraphs needed
	unsigned short   e_ss;                        // Initial (relative) SS value
	unsigned short   e_sp;                        // Initial SP value
	unsigned short   e_csum;                      // Checksum
	unsigned short   e_ip;                        // Initial IP value
	unsigned short   e_cs;                        // Initial (relative) CS value
	unsigned short   e_lfarlc;                    // File address of relocation table
	unsigned short   e_ovno;                      // Overlay number
	unsigned short   e_res[4];                    // Reserved words
	unsigned short   e_oemid;                     // OEM identifier (for e_oeminfo)
	unsigned short   e_oeminfo;                   // OEM information; e_oemid specific
	unsigned short   e_res2[10];                  // Reserved words
	unsigned long    e_lfanew;                    // File address of new exe header
} IMAGE_DOS_HEADER, * PIMAGE_DOS_HEADER;


//@[comment("MVI_tracked")]
typedef struct _IMAGE_EXPORT_DIRECTORY {
	unsigned int      Characteristics;
	unsigned int      TimeDateStamp;
	unsigned short    MajorVersion;
	unsigned short    MinorVersion;
	unsigned int      Name;
	unsigned int      Base;
	unsigned int      NumberOfFunctions;
	unsigned int      NumberOfNames;
	unsigned int      AddressOfFunctions;     // RVA from base of image
	unsigned int      AddressOfNames;         // RVA from base of image
	unsigned int      AddressOfNameOrdinals;  // RVA from base of image
} IMAGE_EXPORT_DIRECTORY, * PIMAGE_EXPORT_DIRECTORY;

/*
unsigned int HashString(unsigned char* str, unsigned long size, int caseSensitive)
{
	unsigned int dwHash = 0, i = 0;
	for (i = 0; (size != 0 && i < size) || str[i] != 0; i++)
	{
		dwHash += str[i];
		if (str[i] >= 0x61 && caseSensitive)
			dwHash -= 0x20;

		dwHash = ROTR32(dwHash, 13);
	}

	return dwHash;
}
*/

void* GetProcAddressWithHash(unsigned int dwModuleFunctionHash)
{
	PPEB PebAddress;
	PMY_PEB_LDR_DATA pLdr;
	PMY_LDR_DATA_TABLE_ENTRY pDataTableEntry;
	void* pModuleBase;
	PIMAGE_NT_HEADERS pNTHeader; // HERE
	unsigned int dwExportDirRVA;
	PIMAGE_EXPORT_DIRECTORY pExportDir; // HERE
	PLIST_ENTRY pNextModule;
	unsigned int dwNumFunctions;
	unsigned short usOrdinalTableIndex;
	unsigned int* pdwFunctionNameBase;
	char* pFunctionName;
	unsigned int dwModuleHash;
	unsigned int dwFunctionHash;
	char* pTempChar;
	unsigned int i;

#if defined(_WIN64)
	PebAddress = (PPEB)__readgsqword(0x60);
#else
	PebAddress = (PPEB)__readfsdword(0x30);
#endif

	pLdr = (PMY_PEB_LDR_DATA)PebAddress->Ldr;
	pNextModule = pLdr->InLoadOrderModuleList.Flink;
	pDataTableEntry = (PMY_LDR_DATA_TABLE_ENTRY)pNextModule;

	while (pDataTableEntry->DllBase != NULL)
	{
		dwModuleHash = 0;
		pModuleBase  = pDataTableEntry->DllBase;
		pNTHeader    = (PIMAGE_NT_HEADERS)((SIZE_T)pModuleBase + ((PIMAGE_DOS_HEADER)pModuleBase)->e_lfanew);

		// Get exported functions of current module. If it does not export any functions, move on to the next module.
		dwExportDirRVA = pNTHeader->OptionalHeader.DataDirectory[0].VirtualAddress;
		if (dwExportDirRVA == 0)
			goto next_entry;

		//////////////////////////////////////////////////
		// Calculate the module hash
		for (i = 0; i < pDataTableEntry->BaseDllName.MaximumLength; i++)
		{
			dwModuleHash = ROTR32(dwModuleHash, 13);

			pTempChar = ((char*)pDataTableEntry->BaseDllName.Buffer + i);

			if (*pTempChar >= 0x61)
			{
				dwModuleHash += *pTempChar - 0x20;
			}
			else
			{
				dwModuleHash += *pTempChar;
			}
		}
		//dwModuleHash = HashString(pDataTableEntry->BaseDllName.Buffer, pDataTableEntry->BaseDllName.MaximumLength, 1);	
		/////////////////////////////////////////////////

		pExportDir = (PIMAGE_EXPORT_DIRECTORY)((SIZE_T)pModuleBase + dwExportDirRVA);


		dwNumFunctions = pExportDir->NumberOfNames;
		pdwFunctionNameBase = (unsigned int*)((char*)pModuleBase + pExportDir->AddressOfNames);

		for (i = 0; i < dwNumFunctions; i++)
		{
			/////////////////////////////////////////////
			// Calculate the function hash
			dwFunctionHash = 0;
			pFunctionName  = (char*)(*pdwFunctionNameBase + (SIZE_T)pModuleBase);

			do
			{
				dwFunctionHash = ROTR32(dwFunctionHash, 13);
				dwFunctionHash += *pFunctionName;
				pFunctionName++;
			} while (*(pFunctionName - 1) != 0);
			//dwFunctionHash = HashString((char*)(*pdwFunctionNameBase + (SIZE_T)pModuleBase), 0, 0);
			/////////////////////////////////////////////

			dwFunctionHash += dwModuleHash;

			if (dwFunctionHash == dwModuleFunctionHash)
			{
				usOrdinalTableIndex = *(unsigned short*)(((SIZE_T)pModuleBase + pExportDir->AddressOfNameOrdinals) + (2 * i));
				return (void*)((SIZE_T)pModuleBase + *(unsigned int*)(((SIZE_T)pModuleBase + pExportDir->AddressOfFunctions) + (4 * usOrdinalTableIndex)));
			}

			pdwFunctionNameBase++;
		}

	next_entry:
		// Get the next loaded module entry
		pDataTableEntry = (PMY_LDR_DATA_TABLE_ENTRY)pDataTableEntry->InLoadOrderLinks.Flink;
	}

	// All modules have been exhausted and the function was not found.
	return NULL;
}