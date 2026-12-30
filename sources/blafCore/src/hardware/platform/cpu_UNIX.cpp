// (hardware\platform\cpu_UNIX.cpp) This file is part of BLAF Core module.
// Licensed under the MIT License. See LICENSE file in the project root for full.

#ifdef BLAF_TARGET_UNIX

#include <hardware/cpu.h>
#include <cpuid.h>

namespace BLAF
{
	void CPU::Cpuid(int out[4], int x) { __cpuid(x, out[0], out[1], out[2], out[3]); }

	std::string CPU::DetectVendor()
	{
		int info[4]{};
		Cpuid(info, 0);
		char vendor[13];
		memcpy(vendor, &info[1], 4);			// EBX
		memcpy(vendor + 4, &info[3], 4);		// EDX
		memcpy(vendor + 8, &info[2], 4);		// ECX
		vendor[12] = 0;
		return vendor;
	}

	std::string CPU::DetectBrand()
	{
		int info[4]{};
		char brand[49]{};

		Cpuid(info, 0x80000000);
		unsigned int maxExt = info[0];
		if (maxExt >= 0x80000004)
		{
			Cpuid((int*)(brand), 0x80000002);
			Cpuid((int*)(brand + 16), 0x80000003);
			Cpuid((int*)(brand + 32), 0x80000004);
		}
		return brand;
	}

	bool CPU::DetectSSE()
	{
		return __builtin_cpu_supports("sse");
	}

	bool CPU::DetectSSE2()
	{
		return __builtin_cpu_supports("sse2");
	}

	bool CPU::DetectSSE3()
	{
		return __builtin_cpu_supports("sse3");
	}

	bool CPU::DetectSSSE3()
	{
		return __builtin_cpu_supports("ssse3");
	}

	bool CPU::DetectSSE41()
	{
		return __builtin_cpu_supports("sse4.1");
	}

	bool CPU::DetectSSE42()
	{
		return __builtin_cpu_supports("sse4.2");
	}

}

#endif
