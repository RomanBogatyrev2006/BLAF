// (hardware\platform\cpu_WIN32.cpp) This file is part of BLAF Core module.
// Licensed under the MIT License. See LICENSE file in the project root for full.

#ifdef BLAF_TARGET_WINDOWS

#include <hardware/cpu.h>
#include <intrin.h>

namespace BLAF
{
	void CPU::Cpuid(int out[4], int x) { __cpuid(out, x); }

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
		int info[4];
		Cpuid(info, 1);
		return (info[3] & (1 << 25)) != 0;
	}

	bool CPU::DetectSSE2()
	{
		int info[4];
		Cpuid(info, 1);
		return (info[3] & (1 << 26)) != 0;
	}

	bool CPU::DetectSSE3()
	{
		int info[4];
		Cpuid(info, 1);
		return (info[2] & (1 << 0)) != 0;
	}

	bool CPU::DetectSSSE3()
	{
		int info[4];
		Cpuid(info, 1);
		return (info[2] & (1 << 9)) != 0;
	}

	bool CPU::DetectSSE41()
	{
		int info[4];
		Cpuid(info, 1);
		return (info[2] & (1 << 19)) != 0;
	}

	bool CPU::DetectSSE42()
	{
		int info[4];
		Cpuid(info, 1);
		return (info[2] & (1 << 20)) != 0;
	}

}

#endif
