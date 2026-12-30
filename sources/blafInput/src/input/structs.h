// (input\structs.h) This file is part of BLAF Input module.
// Licensed under the MIT License. See LICENSE file in the project root for full.

#ifndef BLAFINPUT_INPUT_STRUCTS_H
#define BLAFINPUT_INPUT_STRUCTS_H

#include "enums.h"

namespace BLAF
{
	/** @brief Key state structure. */
	struct KeyState
	{
		/** @brief Key pressed (holding). */
		bool isPressed = false;

		/** @brief Key was just pressed. */
		bool wasPressed = false;

		/** @brief Key was just released. */
		bool wasReleased = true;
	};

	/** @brief Gamepad rumble (viration). */
	struct Rumble
	{
		/** @brief Duration of rumble (in seconds). */
		float duration = 0.0f;

		/** @brief Strength of left rumble motor (from 0.0f to 1.0f). */
		float motorLeft = 0.0f;

		/** @brief Strength of right rumble motor (from 0.0f to 1.0f). */
		float motorRight = 0.0f;
	};

	/** @brief Gamepad information. */
	struct GamepadInfo
	{
		/** @brief Connected to system? */
		bool connected = false;

		/** @brief Type of Gamepad. */
		GamepadTypes type = GamepadTypes::XSeries;

		/** @brief Current battery charge.
		*	
		*	(From 0 to 3)
		*/
		uint8_t battery = 0;
	};

}

#endif
