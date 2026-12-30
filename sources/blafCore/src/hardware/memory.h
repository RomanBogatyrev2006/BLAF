// (hardware\memory.h) This file is part of BLAF Core module.
// Licensed under the MIT License. See LICENSE file in the project root for full.

#ifndef BLAFCORE_HARDWARE_MEMORY_H
#define BLAFCORE_HARDWARE_MEMORY_H

namespace BLAF
{
	class Memory
	{
	public:
		static size_t GetRAMUsage();

		static size_t GetRAMPeakUsage();

		static uint64_t GetRAMMax();

	};

}

#endif
