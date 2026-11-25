// (input\input.h) This file is part of BLAF Input module.
// Licensed under the MIT License. See LICENSE file in the project root for full.

#ifndef BLAFINPUT_INPUT_INPUT_H
#define BLAFINPUT_INPUT_INPUT_H

#include "keycodes.h"

namespace BLAF
{
	struct KeyState
	{
		bool isPressed = false;
		bool wasPressed = false;
		bool wasReleased = true;
	};

	/**	@brief Input (manager) class.
	*
	*	This class is responsible for managing framework's input.
	*	Supports raw input of keyboard and mouse!
	*/
	class Input
	{
	public:
		/** @brief Constructor of class. */
		Input();

		/** @brief Initialize method.
		*
		*	Initializes application's timer.
		* 
		*	@return True, if initialized successfully. Otherwise False.
		*/
		bool Initialize(void* nativeWindow);

		/** @brief Deinitialize method.
		*
		*	Deinitializes application's timer.
		*/
		void Deinitialize();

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

		/** @brief Update method.
		*
		*	Calls on every application update.
		*/
		void Update(float DeltaTime);

		/** @brief Input handling method.
		*
		*	Handles raw input.
		*	This needs to be called on every input event/message of window.
		* 
		*	@param parameter - void pointer to special parameter from window.
		*/
		void InputHandling(void* parameter);
		
		/** @brief Mouse position handling method.
		*
		*	Handles mouse positions (Absolute and Relative).
		*	This needs to be called on every mouse movement event/message of window.
		*
		*	@param absoluteX - Absolute position of mouse by X.
		* 
		*	@param absoluteY - Absolute position of mouse by Y.
		* 
		*	@param relativeX - Relative position of mouse by X.
		* 
		*	@param relativeY - Relative position of mouse by Y.
		*/
		void MousePositionHandling(float absoluteX, float absoluteY, float relativeX, float relativeY);

		
		struct KeyboardInputMap
		{
			KeyState keys[static_cast<int>(KeyCodes::MAX)];
		};


		static KeyState GetKeyState(KeyCodes keyCode);

		/** @brief Is specified key was just pressed? 
		*	
		*	@param keyCode - Key to check is it was just pressed.
		*	
		*	@return True, if was just pressed. Otherwise False.
		*/
		static bool OnKeyPressed(KeyCodes keyCode);
		
		/** @brief Is specified key was just released?
		*
		*	@param keyCode - Key to check is it was just released.
		*
		*	@return True, if was just released. Otherwise False.
		*/
		static bool OnKeyReleased(KeyCodes keyCode);

		/** @brief Is specified key holding?
		*
		*	@param keyCode - Key to check is it holding.
		*
		*	@return True, if it's holding. Otherwise False.
		*/
		static bool IsKeyHolding(KeyCodes keyCode);


		/** @brief Get absolute mouse position by X (Horizontal).
		* 
		*	@return Absolute mouse position by X (Horizontal).
		*/
		static int32_t GetMouseX();

		/** @brief Get absolute mouse position by Y (Vertical).
		*
		*	@return Absolute mouse position by Y (Vertical).
		*/
		static int32_t GetMouseY();

		/** @brief Set absolute mouse position by X (Horizontal).
		*
		*	@param newX - New absolute mouse position by X (Horizontal).
		*/
		static void SetMouseX(int32_t newX);

		/** @brief Set absolute mouse position by Y (Vertical).
		*
		*	@param newY - New absolute mouse position by Y (Vertical).
		*/
		static void SetMouseY(int32_t newY);
		
		/** @brief Set absolute mouse position.
		*
		*	@param newX - New absolute mouse position by X (Horizontal).
		* 
		*	@param newY - New absolute mouse position by Y (Vertical).
		*/
		static void SetMousePosition(int32_t newX, int32_t newY);

		/** @brief Get mouse delta by X (Horizontal).
		*
		*	@return Mouse delta by X (Horizontal).
		*/
		static float GetMouseDeltaX();

		/** @brief Get mouse delta by Y (Vertical).
		*
		*	@return Mouse delta by Y (Vertical).
		*/
		static float GetMouseDeltaY();

	private:
		void UpdateKeyboardInput();

		void UpdateMouseInput();

		void UpdateGamepadInput();


		/** @brief Map of input keys. */
		static KeyboardInputMap mKeyboard;


		/** @brief Mouse delta by X. */
		static float mMouseDeltaX;

		/** @brief Mouse delta by Y. */
		static float mMouseDeltaY;


		/** @brief Absolute mouse position by X.
		*	
		*	Absolute - relative to screens.
		*/
		static int32_t mMouseX;

		/** @brief Absolute mouse position by Y.
		*
		*	Absolute - relative to screens.
		*/
		static int32_t mMouseY;


		/** @brief Relative mouse position by Y.
		*
		*	Relative - relative to framework's window.
		*/
		static int32_t mMouseRelX;

		/** @brief Relative mouse position by X.
		*
		*	Relative - relative to framework's window.
		*/
		static int32_t mMouseRelY;


		/** @brief Wheel scroll. */			// <---- NEED TO BE REDACTED!
		static float mWheel;


		/** @brief Array of connected gamepads. */
		bool mGamepads[4];
	};

}

#endif