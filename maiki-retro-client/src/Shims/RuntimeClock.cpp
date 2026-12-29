#include <windows.h>
#include <time.h>
#include "RuntimeClock.h"

#pragma warning(disable:4073)
#pragma init_seg(lib)

static unsigned __int64	RuntimeClockNow()
{
	FILETIME	ft;
	::GetSystemTimeAsFileTime(&ft);
	return (unsigned __int64)ft.dwLowDateTime + (((unsigned __int64)ft.dwHighDateTime) << 32);
}

static unsigned __int64	s_nRuntimeClockStart = RuntimeClockNow();

clock_t	RuntimeClockFrom(unsigned __int64 nNow, unsigned __int64 nStart)
{
	return (clock_t)((nNow - nStart) / 10000);
}

unsigned __int64	RuntimeClockStart()
{
	return s_nRuntimeClockStart;
}

extern "C" clock_t __cdecl clock(void)
{
	return RuntimeClockFrom(RuntimeClockNow(), s_nRuntimeClockStart);
}
