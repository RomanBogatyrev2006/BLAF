// (input\input.h) This file is part of BLAF Input module.
// Licensed under the MIT License. See LICENSE file in the project root for full.

#ifndef BLAFINPUT_INPUT_INPUT_H
#define BLAFINPUT_INPUT_INPUT_H

#include "keycodes.h"
#include "structs.h"

namespace BLAF
{
	/**	@brief Input (manager) class.
	*
	*	This class is responsible for managing framework's input.
	*	Supports raw input of keyboard, mouse and gamepad (not raw).
	*/
	class Input
	{
	public:
		/** @brief Constructor of class. */
		Input(bool handleInputWithoutFocus = false);

		/** @brief Initialize method.
		*
		*	Initializes input manager.
		* 
		*	@return True, if initialized successfully. Otherwise False.
		*/
		bool Initialize(void* windowPointer);

		/** @brief Deinitialize method.
		*
		*	Deinitializes input manager.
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
		*	
		*	@param deltaTime - Delta time for consistent time-based
		*	calculations, regardless of current FPS.
		*/
		void Update(float deltaTime);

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
		*	This needs to be called on every mouse movement
		*	event/message of window.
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

		struct MouseInputMap
		{
			KeyState keys[static_cast<int>(MouseCodes::MAX)];
		};


		/**	@name Setters
		*	@{
		*/

		/** @brief Set absolute mouse position by X (Horizontal).
		*
		*	@param newX - New absolute mouse position by X (Horizontal).
		*/
		void SetMouseX(int32_t newX);

		/** @brief Set absolute mouse position by Y (Vertical).
		*
		*	@param newY - New absolute mouse position by Y (Vertical).
		*/
		void SetMouseY(int32_t newY);

		/** @brief Set absolute mouse position.
		*
		*	@param newX - New absolute mouse position by X (Horizontal).
		*
		*	@param newY - New absolute mouse position by Y (Vertical).
		*/
		void SetMousePosition(int32_t newX, int32_t newY);
		
		/** @} */


		/**	@name Getters
		*	@{
		*/

		/** @brief Get key state of specified key code. */
		KeyState GetKeyState(KeyCodes keyCode);

		/** @brief Get absolute mouse position by X (Horizontal).
		*
		*	@return Absolute mouse position by X (Horizontal).
		*/
		int32_t GetMouseX();

		/** @brief Get absolute mouse position by Y (Vertical).
		*
		*	@return Absolute mouse position by Y (Vertical).
		*/
		int32_t GetMouseY();

		/** @brief Get relative mouse position by X (Horizontal).
		*
		*	@return Relative (to window) mouse position by X (Horizontal).
		*/
		int32_t GetMouseRelativeX();

		/** @brief Get relative mouse position by Y (Vertical).
		*
		*	@return Relative (to window) mouse position by Y (Vertical).
		*/
		int32_t GetMouseRelativeY();

		/** @brief Get mouse delta by X (Horizontal).
		*
		*	@return Mouse delta by X (Horizontal).
		*/
		float GetMouseDeltaX();

		/** @brief Get mouse delta by Y (Vertical).
		*
		*	@return Mouse delta by Y (Vertical).
		*/
		float GetMouseDeltaY();

		/** @} */


		/**	@name Input methods
		*	@{
		*/

		/** @brief Is specified key was just pressed? 
		*	
		*	@param keyCode - Key to check is it was just pressed.
		*	
		*	@return True, if was just pressed. Otherwise False.
		*/
		bool OnKeyPressed(KeyCodes keyCode);
		
		/** @brief Is specified key was just released?
		*
		*	@param keyCode - Key to check is it was just released.
		*
		*	@return True, if was just released. Otherwise False.
		*/
		bool OnKeyReleased(KeyCodes keyCode);

		/** @brief Is specified key holding?
		*
		*	@param keyCode - Key to check is it holding.
		*
		*	@return True, if it's holding. Otherwise False.
		*/
		bool IsKeyHolding(KeyCodes keyCode);


		/** @brief Is specified mouse button was just pressed?
		*
		*	@param mouseCode - Mouse button to check is it was just pressed.
		*
		*	@return True, if was just pressed. Otherwise False.
		*/
		bool OnMouseButtonPressed(MouseCodes mouseCode);

		/** @brief Is specified mouse button was just released?
		*
		*	@param mouseCode - Mouse button to check is it was just released.
		*
		*	@return True, if was just released. Otherwise False.
		*/
		bool OnMouseButtonReleased(MouseCodes mouseCode);

		/** @brief Is specified mouse button holding?
		*
		*	@param mouseCode - Mouse button to check is it holding.
		*
		*	@return True, if it's holding. Otherwise False.
		*/
		bool IsMouseButtonHolding(MouseCodes mouseCode);

		/** @} */
		

		/**	@name Gamepad control
		*	@{
		*/

		/** @brief Add rumble (vibration) effect to gamepad.
		*
		*	@param duration - Duration of rumble effect.
		*
		*	@param motorLeft - Strength of left rumble motor.
		*
		*	@param motorRight - Strength of right rumble motor.
		*/
		void AppendRumble(float duration, float motorLeft, float motorRight);

		/** @brief Clear all rumble (vibration) effects from gamepad. */
		void ClearRumble();

		/** @} */

	private:
		/** @brief Update keyboard input. */
		void UpdateKeyboardInput();

		/** @brief Update mouse input. */
		void UpdateMouseInput();

		/** @brief Update gamepad input. */
		void UpdateGamepadInput(float deltaTime);


		void* mWindowPointer;

		bool bInputWithoutFocus;


		/** @brief Map of input keys. */
		static KeyboardInputMap mKeyboard;

		/** @brief Map of mouse buttons. */
		static MouseInputMap mMouse;


		/** @brief Mouse delta by X. */
		float mMouseDeltaX;

		/** @brief Mouse delta by Y. */
		float mMouseDeltaY;


		/** @brief Absolute mouse position by X.
		*	
		*	Absolute - relative to screens.
		*/
		int32_t mMouseX;

		/** @brief Absolute mouse position by Y.
		*
		*	Absolute - relative to screens.
		*/
		int32_t mMouseY;


		/** @brief Relative mouse position by Y.
		*
		*	Relative - relative to framework's window.
		*/
		int32_t mMouseRelX;

		/** @brief Relative mouse position by X.
		*
		*	Relative - relative to framework's window.
		*/
		int32_t mMouseRelY;


		/** @brief How much mouse wheel was scrolled. */
		float mWheel;


		/** @brief Array of connected gamepads. */
		GamepadInfo mGamepads[4];

		/** @brief Array of gamepad rumbles (vibrations) */
		std::vector<Rumble> mRumbles;

		/** @brief Current strength of left rumble motor. */
		float mRumbleLeftMotor;

		/** @brief Current strength of right rumble motor. */
		float mRumbleRightMotor;

	};

}

#endif