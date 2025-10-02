// Author: Diego Garcia Iglesias (dgarcia - TNT) 
#pragma once


#define STATUS_SUCCESS 0x00000000
#define STATUS_ERROR   0xFFFFFFFF

// Miscelaneous utilities
#define NULL ((void *)0)

#if defined(_WIN64)
#define SIZE_T  unsigned long long
#define INDEX_T long long
#else
#define SIZE_T  unsigned long
#define INDEX_T long
#endif

typedef int BOOL;


//
// The INT_PTR is guaranteed to be the same size as a pointer.  Its
// size with change with pointer size (32/64).  It should be used
// anywhere that a pointer is cast to an integer type. UINT_PTR is
// the unsigned variation.
//
// __int3264 is intrinsic to 64b MIDL but not to old MIDL or to C compiler.
//
#if ( defined(__midl) && (501 < __midl) )

typedef [public] __int3264 INT_PTR, * PINT_PTR;
typedef [public] unsigned __int3264 UINT_PTR, * PUINT_PTR;

typedef [public] __int3264 LONG_PTR, * PLONG_PTR;
typedef [public] unsigned __int3264 ULONG_PTR, * PULONG_PTR;

#else  // midl64
// old midl and C++ compiler

#if defined(_WIN64)
typedef __int64          INT_PTR,  * PINT_PTR;
typedef unsigned __int64 UINT_PTR, * PUINT_PTR;

typedef __int64          LONG_PTR,  * PLONG_PTR;
typedef unsigned __int64 ULONG_PTR, * PULONG_PTR;

#define __int3264 __int64

#else
typedef _W64 int          INT_PTR,  * PINT_PTR;
typedef _W64 unsigned int UINT_PTR, * PUINT_PTR;

typedef _W64 long          LONG_PTR,  * PLONG_PTR;
typedef _W64 unsigned long ULONG_PTR, * PULONG_PTR;

#define __int3264   __int32

#endif
#endif // midl64

#define INVALID_HANDLE_VALUE ((void*)(LONG_PTR)-1)

#define PIPE_ACCESS_DUPLEX   0x00000003
#define FILE_FLAG_OVERLAPPED 0x40000000

//#define PIPE_TYPE_BYTE             0x00000000
//#define PIPE_READMODE_BYTE         0x00000000
#define PIPE_TYPE_MESSAGE            0x00000004
#define PIPE_READMODE_MESSAGE        0x00000002

#define PIPE_WAIT                  0x00000000
#define PIPE_ACCEPT_REMOTE_CLIENTS 0x00000000

#define PIPE_UNLIMITED_INSTANCES 255



typedef struct _SECURITY_ATTRIBUTES
{
    unsigned long nLength;
    void*         lpSecurityDescriptor;
    BOOL          bInheritHandle;
} SECURITY_ATTRIBUTES, * PSECURITY_ATTRIBUTES;

typedef struct _OVERLAPPED
{
	unsigned long* Internal;
	ULONG_PTR      InternalHigh;
	union {
		struct {
			unsigned long Offset;
			unsigned long OffsetHigh;
		} DUMMYSTRUCTNAME;
		void* Pointer;
	} DUMMYUNIONNAME;
	void* hEvent;
} OVERLAPPED, * LPOVERLAPPED;

typedef unsigned long(__stdcall* LPTHREAD_START_ROUTINE) (void* lpThreadParameter);


typedef struct _SID_IDENTIFIER_AUTHORITY {
    unsigned char Value[6];
} SID_IDENTIFIER_AUTHORITY, * PSID_IDENTIFIER_AUTHORITY;

#define ANYSIZE_ARRAY 1    

typedef struct _SID {
    unsigned char            Revision;
    unsigned char            SubAuthorityCount;
    SID_IDENTIFIER_AUTHORITY IdentifierAuthority;
#ifdef MIDL_PASS
    [size_is(SubAuthorityCount)] unsigned long SubAuthority[*];
#else // MIDL_PASS
    unsigned long SubAuthority[ANYSIZE_ARRAY];
#endif // MIDL_PASS
} SID, * PSID;

typedef struct _ACL {
    unsigned char  AclRevision;
    unsigned char  Sbz1;
    unsigned short AclSize;
    unsigned short AceCount;
    unsigned short Sbz2;
} ACL;
typedef ACL* PACL;

typedef unsigned short SECURITY_DESCRIPTOR_CONTROL, * PSECURITY_DESCRIPTOR_CONTROL;

typedef struct _SECURITY_DESCRIPTOR {
    unsigned char               Revision;
    unsigned char               Sbz1;
    SECURITY_DESCRIPTOR_CONTROL Control;
    PSID                        Owner;
    PSID                        Group;
    PACL                        Sacl;
    PACL                        Dacl;
} SECURITY_DESCRIPTOR, * PSECURITY_DESCRIPTOR;

typedef struct _SMB_PIPE_SEC_ATTR
{
    PSID                 Sid;
    PSID                 SidLow;
    PACL                 SAcl;
    PSECURITY_DESCRIPTOR SecDec;
} SMB_PIPE_SEC_ATTR, * PSMB_PIPE_SEC_ATTR;

typedef enum _ACCESS_MODE
{
    NOT_USED_ACCESS = 0,
    GRANT_ACCESS,
    SET_ACCESS,
    DENY_ACCESS,
    REVOKE_ACCESS,
    SET_AUDIT_SUCCESS,
    SET_AUDIT_FAILURE
} ACCESS_MODE;

typedef enum _TRUSTEE_FORM
{
    TRUSTEE_IS_SID,
    TRUSTEE_IS_NAME,
    TRUSTEE_BAD_FORM,
    TRUSTEE_IS_OBJECTS_AND_SID,
    TRUSTEE_IS_OBJECTS_AND_NAME
} TRUSTEE_FORM;

typedef enum _TRUSTEE_TYPE
{
    TRUSTEE_IS_UNKNOWN,
    TRUSTEE_IS_USER,
    TRUSTEE_IS_GROUP,
    TRUSTEE_IS_DOMAIN,
    TRUSTEE_IS_ALIAS,
    TRUSTEE_IS_WELL_KNOWN_GROUP,
    TRUSTEE_IS_DELETED,
    TRUSTEE_IS_INVALID,
    TRUSTEE_IS_COMPUTER
} TRUSTEE_TYPE;

typedef enum _MULTIPLE_TRUSTEE_OPERATION {
    NO_MULTIPLE_TRUSTEE,
    TRUSTEE_IS_IMPERSONATE
} MULTIPLE_TRUSTEE_OPERATION;

typedef enum _SE_OBJECT_TYPE {
    SE_UNKNOWN_OBJECT_TYPE,
    SE_FILE_OBJECT,
    SE_SERVICE,
    SE_PRINTER,
    SE_REGISTRY_KEY,
    SE_LMSHARE,
    SE_KERNEL_OBJECT,
    SE_WINDOW_OBJECT,
    SE_DS_OBJECT,
    SE_DS_OBJECT_ALL,
    SE_PROVIDER_DEFINED_OBJECT,
    SE_WMIGUID_OBJECT,
    SE_REGISTRY_WOW64_32KEY,
    SE_REGISTRY_WOW64_64KEY
} SE_OBJECT_TYPE;

typedef struct _GUID {
    unsigned long  Data1;
    unsigned short Data2;
    unsigned short Data3;
    unsigned char  Data4[8];
} GUID;

typedef struct _OBJECTS_AND_SID {
    unsigned long ObjectsPresent;
    GUID          ObjectTypeGuid;
    GUID          InheritedObjectTypeGuid;
    SID*          pSid;
} OBJECTS_AND_SID, * POBJECTS_AND_SID;

typedef struct _OBJECTS_AND_NAME_W {
    unsigned long   ObjectsPresent;
    SE_OBJECT_TYPE  ObjectType;
    unsigned short* ObjectTypeName;
    unsigned short* InheritedObjectTypeName;
    unsigned short* ptstrName;
} OBJECTS_AND_NAME_W, * POBJECTS_AND_NAME_W;

typedef struct _TRUSTEE_W
{
    struct _TRUSTEE_W* pMultipleTrustee;
    MULTIPLE_TRUSTEE_OPERATION  MultipleTrusteeOperation;
    TRUSTEE_FORM                TrusteeForm;
    TRUSTEE_TYPE                TrusteeType;
    // This member is not null-terminated as it may be used to hold strings, which are null-terminated or 
    // SID, which are not null-terminated.
    unsigned short*             ptstrName;
} TRUSTEE_W, * PTRUSTEE_W, TRUSTEEW, * PTRUSTEEW;

typedef struct _EXPLICIT_ACCESS_W {
    unsigned long grfAccessPermissions;
    ACCESS_MODE   grfAccessMode;
    unsigned long grfInheritance;
    TRUSTEE_W     Trustee;
} EXPLICIT_ACCESS_W, * PEXPLICIT_ACCESS_W, EXPLICIT_ACCESSW, * PEXPLICIT_ACCESSW;

#define SECURITY_WORLD_SID_AUTHORITY       {0,0,0,0,0,1}
#define SECURITY_MANDATORY_LABEL_AUTHORITY {0,0,0,0,0,16}
#define STANDARD_RIGHTS_ALL                (0x001F0000L)
#define SPECIFIC_RIGHTS_ALL                (0x0000FFFFL)
#define ERROR_SUCCESS                      0L
#define MAX_PATH                           260
#define SECURITY_MANDATORY_LOW_RID         (0x00001000L)
#define ACL_REVISION_DS                    (4)
#define NO_PROPAGATE_INHERIT_ACE           (0x4)
#define SECURITY_DESCRIPTOR_MIN_LENGTH     (sizeof(SECURITY_DESCRIPTOR))
#define SECURITY_DESCRIPTOR_REVISION       (1)
#define NO_INHERITANCE                     0x0
#define SECURITY_WORLD_RID                 (0x00000000L)
#define LMEM_ZEROINIT 0x40












// Access mask for GENERIC_READ | GENERIC_WRITE
#define GENERIC_READ                  0x80000000
#define GENERIC_WRITE                 0x40000000
#define SECURITY_DESCRIPTOR_REVISION  0x1
#define SE_DACL_PRESENT               0x0004

// ACCESS_ALLOWED_ACE for "Everyone" with GENERIC_READ | GENERIC_WRITE (0x80000000 | 0x40000000)
typedef struct {
    unsigned char  AceType;
    unsigned char  AceFlags;
    unsigned short AceSize;
    unsigned long  AccessMask;
    unsigned char  SidStart[8 + 4]; // 8 bytes for IdentifierAuthority+SubAuthCount, 4 bytes for one subauthority
} ACCESS_ALLOWED_ACE_MANUAL;

typedef struct {
    unsigned char  AclRevision;
    unsigned char  Sbz1;
    unsigned short AclSize;
    unsigned short AceCount;
    unsigned short Sbz2;
    ACCESS_ALLOWED_ACE_MANUAL Ace;
} ACL_MANUAL;

typedef struct {
    unsigned char  Revision;
    unsigned char  Sbz1;
    unsigned short Control;
    void* Owner; // can be NULL for this example
    void* Group; // can be NULL for this example
    void* Sacl;  // can be NULL for this example
    void* Dacl;  // pointer to our ACL_MANUAL
} SECURITY_DESCRIPTOR_MANUAL;