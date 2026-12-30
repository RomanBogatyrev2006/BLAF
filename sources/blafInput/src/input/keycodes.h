// (input\keycodes.h) This file is part of BLAF Input module.
// Licensed under the MIT License. See LICENSE file in the project root for full.

#ifndef BLAFINPUT_INPUT_KEYCODES_H
#define BLAFINPUT_INPUT_KEYCODES_H

namespace BLAF
{
	/** @brief List of all keyboard key codes. 
	*	
	*	This key codes is platform independent.
	*/
	enum class KeyCodes : uint8_t
	{
		Undefined			= 0x00,			// Undefined key
		
		// --Numeric keys--

		Numeric_0			= 0x01,			// 0 key
		Numeric_1			= 0x02,			// 1 key
		Numeric_2			= 0x03,			// 2 key
		Numeric_3			= 0x04,			// 3 key
		Numeric_4			= 0x05,			// 4 key
		Numeric_5			= 0x06,			// 5 key
		Numeric_6			= 0x07,			// 6 key
		Numeric_7			= 0x08,			// 7 key
		Numeric_8			= 0x09,			// 8 key
		Numeric_9			= 0x0A,			// 9 key
		
		// --Letter keys--

		Letter_A			= 0x0B,			// A key
		Letter_B			= 0x0C,			// B key
		Letter_C			= 0x0D,			// C key
		Letter_D			= 0x0E,			// D key
		Letter_E			= 0x0F,			// E key
		Letter_F			= 0x10,			// F key
		Letter_G			= 0x11,			// G key
		Letter_H			= 0x12,			// H key
		Letter_I			= 0x13,			// I key
		Letter_J			= 0x14,			// J key
		Letter_K			= 0x15,			// K key
		Letter_L			= 0x16,			// L key
		Letter_M			= 0x17,			// M key
		Letter_N			= 0x18,			// N key
		Letter_O			= 0x19,			// O key
		Letter_P			= 0x1A,			// P key
		Letter_Q			= 0x1B,			// Q key
		Letter_R			= 0x1C,			// R key
		Letter_S			= 0x1D,			// S key
		Letter_T			= 0x1E,			// T key
		Letter_U			= 0x1F,			// U key
		Letter_V			= 0x20,			// V key
		Letter_W			= 0x21,			// W key
		Letter_X			= 0x22,			// X key
		Letter_Y			= 0x23,			// Y key
		Letter_Z			= 0x24,			// Z key

		// --Modificators keys--

		Shift_Left			= 0x25,			// LEFT Shift
		Shift_Right			= 0x26,			// RIGHT Shift
		Shift				= 0x27,			// Shift

		Alt_Left			= 0x28,			// LEFT Alt
		Alt_Right			= 0x29,			// RIGHT Alt
		Alt					= 0x2A,			// Alt
		
		Ctrl_Left			= 0x2B,			// LEFT Ctrl
		Control_Left		= 0x2B,			// LEFT Control (Alias to LEFT Ctrl)
		Ctrl_Right			= 0x2C,			// RIGHT Ctrl
		Control_Right		= 0x2C,			// RIGHT Control (Alias to RIGHT Ctrl)
		Ctrl				= 0x2D,			// Ctrl
		Control				= 0x2D,			// Control (Alias to Ctrl)

		// --Control keys--

		Spacebar			= 0x2E,			// Space / Space bar
		Backspace			= 0x2F,			// Backspace
		Escape				= 0x30,			// Escape (ESC)
		Enter				= 0x31,			// Enter
		Return				= 0x31,			// Return (Alias to Enter)
		Application			= 0x32,			// Application key (Key that opens context menu)
		Menu				= 0x32,			// Menu (Alias to Application key)
		Tilde				= 0x33,			// Tilde
		Tab					= 0x34,			// Tab
		Meta_Left			= 0x35,			// LEFT Meta key
		Windows_Left		= 0x35,			// LEFT Windows key (Alias to LEFT Meta key)
		Meta_Right			= 0x36,			// RIGHT Meta key
		Windows_Right		= 0x36,			// RIGHT Windows key (Alias to RIGHT Meta key)
		Meta				= 0x37,			// Meta key
		Windows				= 0x37,			// Windows key (Alias to Meta key)

		// --"Lock" keys--

		CapsLock			= 0x38,			// Caps Lock
		NumLock				= 0x39,			// Num Lock
		ScrollLock			= 0x3A,			// Scroll Lock

		// --Functional keys--

		F1					= 0x3B,			// F1
		F2					= 0x3C,			// F2
		F3					= 0x3D,			// F3
		F4					= 0x3E,			// F4
		F5					= 0x3F,			// F5
		F6					= 0x40,			// F6
		F7					= 0x41,			// F7
		F8					= 0x42,			// F8
		F9					= 0x43,			// F9
		F10					= 0x44,			// F10
		F11					= 0x45,			// F11
		F12					= 0x46,			// F12
		
		// --"Math" keys--

		Minus				= 0x47,			// Minus key (-)
		Equal				= 0x48,			// Equal key (=)
		Semicolon			= 0x49,			// Semicolon key (;)
		Quote				= 0x4A,			// Quote key (')
		Slash				= 0x4B,			// Slash (/)
		Backslash			= 0x4C,			// Back slash (\)

		// --Numpad keys--

		Numpad_0			= 0x4D,			// 0 key on Numpad
		Numpad_1			= 0x4E,			// 1 key on Numpad
		Numpad_2			= 0x4F,			// 2 key on Numpad
		Numpad_3			= 0x50,			// 3 key on Numpad
		Numpad_4			= 0x51,			// 4 key on Numpad
		Numpad_5			= 0x52,			// 5 key on Numpad
		Numpad_6			= 0x53,			// 6 key on Numpad
		Numpad_7			= 0x54,			// 7 key on Numpad
		Numpad_8			= 0x55,			// 8 key on Numpad
		Numpad_9			= 0x56,			// 9 key on Numpad
		Numpad_Enter		= 0x57,			// Enter on Numpad
		Numpad_Return		= 0x57,			// Return on Numpad (Alias to Enter on Numpad)
		Numpad_Slash		= 0x58,			// Slash key (/) on Numpad
		Numpad_Asterisk		= 0x59,			// Asterisk key (*) on Numpad
		Numpad_Minus		= 0x5A,			// Minus key (-) on Numpad
		Numpad_Plus			= 0x5B,			// Plus key (+) on Numpad
		Numpad_Period		= 0x5C,			// Period key (.) on Numpad
		
		// --Other keys--

		Period				= 0x5D,			// Period key (.)
		Comma				= 0x5E,			// Comma key (,)
		Bracket_Left		= 0x5F,			// LEFT Bracket key ([ / {)
		Bracket_Right		= 0x60,			// RIGHT Bracket key (] / })
		Delete				= 0x61,			// Delete key
		Insert				= 0x62,			// Insert key
		Home				= 0x63,			// Home key
		End					= 0x64,			// End key
		PageUp				= 0x65,			// Page Up key
		PageDown			= 0x66,			// Page Down key

		// --Arrow keys--

		Arrow_Left			= 0x67,			// LEFT Arrow key
		Arrow_Right			= 0x68,			// RIGHT Arrow key
		Arrow_Up			= 0x69,			// UP Arrow key
		Arrow_Down			= 0x6A,			// DOWN Arrow key

		MAX					= 0x6B			// Maximum
	};

	/** @brief List of all mouse button codes.
	* 
	*	This mouse button codes is platform independent.
	*/
	enum class MouseCodes : uint8_t
	{
		Undefined			= 0x00,			// Undefined button

		LeftButton			= 0x01,			// LEFT Mouse button
		MiddleButton		= 0x02,			// MIDDLE Mouse button
		RightButton			= 0x03,			// RIGHT Mouse button

		Button1				= 0x01,			// 1st Mouse button (Alias to LEFT Mouse button)
		Button2				= 0x03,			// 2nd Mouse button (Alias to RIGHT Mouse button)
		Button3				= 0x02,			// 3rd Mouse button (Alias to MIDDLE Mouse button)
		
		ExtraButton1		= 0x04,			// 1st Extra Mouse button
		ExtraButton2		= 0x05,			// 2nd Extra Mouse button

		XButton1			= 0x04,			// Windows XButton 1 (Alias to 1st Extra Mouse button)
		XButton2			= 0x05,			// Windows XButton 2 (Alias to 2nd Extra Mouse button)

		MAX					= 0x06			// Maximum
	};

	/** @brief Scan code to Key code converter method.
	*
	*	Converts platform dependent scan code to platform independent framework's key code.
	*
	*	@param scanCode - Scan code of key.
	*
	*	@param parameter0 - First platform specific parameter.
	*
	*	@param paremeter1 - Second platform specific parameter.
	*
	*	@return Key code.
	*/
	KeyCodes ConvertScanCodeToKeyCodes(uint16_t scanCode, bool parameter0, bool parameter1);

	/** @brief Key code to String of key converter method.
	*
	*	Converts framework's key code to the string representation of key code.
	*
	*	@param scanCode - Key code.
	*
	*	@return String of key code.
	*/
	std::string GetKeyCodeString(KeyCodes keyCode);

}

#endif