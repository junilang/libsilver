#if !LIBSILVER_NT_DEPENDS
	#define LIBSILVER_NT_DEPENDS true

	#if !LIBSILVER_CORE_INCLUDE
		#include "../silver_core.h"
	#endif

	// fix for cross compilation from linux
	#if !defined(_WIN32_WINNT) && !defined(NTDD_VERSION)
		#define _WIN32_WINNT _WIN32_WINNT_WIN10
		#define NTDD_VERSION NTDDI_WIN10_RS5
	#endif

	#define WIN32_LEAN_AND_MEAN true
	#define NOGDI true
	#define NOUSER true
	#define NOMINMAX true
		#include <windows.h>

	#undef WIN32_LEAN_AND_MEAN
	#undef NOGDI

#endif
