// (hardware\cpu.h) This file is part of BLAF Core module.
// Licensed under the MIT License. See LICENSE file in the project root for full.

#ifndef BLAFCORE_HARDWARE_CPU_H
#define BLAFCORE_HARDWARE_CPU_H

namespace BLAF
{
	class CPU
	{
	public:
		/** @brief Platform independent shortcut to __cpuid method. */
		static void Cpuid(int out[4], int x);

		/** @brief Detect CPU vendor.
		*	
		*	@return CPU vendor string.
		*/
		static std::string DetectVendor();

		/** @brief Detect CPU brand.
		*
		*	@return CPU brand string.
		*/
		static std::string DetectBrand();

		/** @brief Detect is CPU supports SSE.
		*
		*	(Show me modern CPU that doesn't supports SSE)
		* 
		*	@return True, if supports. Otherwise False.
		*/
		static bool DetectSSE();

		/** @brief Detect is CPU supports SSE2.
		*
		*	(And again... Show me modern CPU that doesn't supports SSE2)
		*
		*	@return True, if supports. Otherwise False.
		*/
		static bool DetectSSE2();

		/** @brief Detect is CPU supports SSE3.
		*
		*	@return True, if supports. Otherwise False.
		*/
		static bool DetectSSE3();

		/** @brief Detect is CPU supports SSSE3.
		*
		*	@return True, if supports. Otherwise False.
		*/
		static bool DetectSSSE3();

		/** @brief Detect is CPU supports SSE4.1.
		*
		*	@return True, if supports. Otherwise False.
		*/
		static bool DetectSSE41();

		/** @brief Detect is CPU supports SSE4.2.
		*
		*	@return True, if supports. Otherwise False.
		*/
		static bool DetectSSE42();
	};
}

#endif