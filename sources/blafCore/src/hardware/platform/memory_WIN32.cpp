// (hardware\platform\memory_WIN32.h) This file is part of BLAF Core module.
// Licensed under the MIT License. See LICENSE file in the project root for full.

#ifdef BLAF_TARGET_WINDOWS

#include <hardware/memory.h>
#include <Windows.h>
#include <Psapi.h>
#include <logger/logger.h>

namespace BLAF
{
	size_t Memory::GetRAMUsage()
	{
		// https://stackoverflow.com/questions/77988344/get-memory-usage-of-this-process-c-win32
		PROCESS_MEMORY_COUNTERS pmc;
		if (GetProcessMemoryInfo(::GetCurrentProcess(), &pmc, sizeof(pmc)))
		{
			return (pmc.WorkingSetSize / 1024);
		}
		return 0;
	}

	size_t Memory::GetRAMPeakUsage()
	{
		// https://stackoverflow.com/questions/77988344/get-memory-usage-of-this-process-c-win32
		PROCESS_MEMORY_COUNTERS pmc;
		if (GetProcessMemoryInfo(::GetCurrentProcess(), &pmc, sizeof(pmc)))
		{
			return (pmc.PeakWorkingSetSize / 1024);
		}
		return 0;
	}

	uint64_t Memory::GetRAMMax()
	{
		// https://cplusplus.com/forum/general/94772/
		MEMORYSTATUSEX status;
		status.dwLength = sizeof(status);
		GlobalMemoryStatusEx(&status);

		return status.ullTotalPhys;
	}

}

#endif
