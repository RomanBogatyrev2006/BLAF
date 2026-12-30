// (input\enums.h) This file is part of BLAF Input module.
// Licensed under the MIT License. See LICENSE file in the project root for full.

#ifndef BLAFINPUT_INPUT_ENUMS_H
#define BLAFINPUT_INPUT_ENUMS_H

namespace BLAF
{
	/** @brief Gamepad types. */
	enum class GamepadTypes : uint8_t
	{
		/** @brief Undefined gamepad type. */
		Undefined	= 0x00,

		/** @brief Gamepad of Microsoft Xbox 360. */
		X360		= 0x01,

		/** @brief Gamepad of Microsoft Xbox One. */
		XOne		= 0x02,

		/** @brief Gamepad of Microsoft Xbox Series. */
		XSeries		= 0x03,

		/** @brief Gamepad of Sony Playstation 3 (DualShock 3). */
		DS3			= 0x04,

		/** @brief Gamepad of Sony Playstation 4 (DualShock 4). */
		DS4			= 0x05,

		/** @brief Gamepad of Sony Playstation 5 (DualSense). */
		DS5			= 0x06,

		/** @brief Gamepad(s) of Nintendo Switch (Joy-Cons). */
		JoyC		= 0x07,

		/** @brief Gamepad of Nintendo Switch (Pro Controller). */
		NProC		= 0x08,

		/** @brief Gamepad(s) of Nintendo Switch 2 (Joy-Cons 2). */
		JoyC2		= 0x09,

		/** @brief Gamepad of Nintendo Switch 2 (Pro Controller 2). */
		NProC2		= 0x0A

	};

}

#endif
