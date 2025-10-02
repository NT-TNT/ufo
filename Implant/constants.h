// Author: Diego Garcia Iglesias (dgarcia - TNT)
#pragma once

// MODE: Define `UNPRIVILEGED_ACCESSIBLE_BACKDOOR` so not only local administrator can access the named pipe
#define UNPRIVILEGED_ACCESSIBLE_BACKDOOR

// Constant definitions
#define IO_TRANSPORT_BUFFER_SIZE 64 * 1024

// Architecture IDs
#if defined _WIN64
	#define ARCHITECTURE_ID 0x0BF6
#elif defined _WINARM
	#define ARCHITECTURE_ID 0x9E32
#elif defined _WIN86
	#define ARCHITECTURE_ID 0x503A
#endif

