// (time\fpslimit.h) This file is part of BLAF Core module.
// Licensed under the MIT License. See LICENSE file in the project root for full.

#ifndef BLAFCORE_TIME_FPSLIMIT_H
#define BLAFCORE_TIME_FPSLIMIT_H

namespace BLAF
{
	/** @brief FPS limiter class.
	*	
	*	Handles FPS Limit.
	*/
	class FPSLimiter
	{
	public:
		/** @brief Begin frame method.
		*
		*	Calls on every begining of application update.
		*/
		void BeginFrame();

		/** @brief End frame method.
		*
		*	Calls on every ending of application update.
		*/
		void EndFrame();

		/** @brief Set FPS limit.
		*	
		*	@param fps - target FPS to limit. (If 0 -> limit disabled)
		*/
		static void SetLimit(uint16_t fps);


		static void SetEnabled(bool enabled);

	private:
		static inline bool sEnabled = false;
		static inline uint16_t sTargetFPS = 60;
	};

}

#endif
