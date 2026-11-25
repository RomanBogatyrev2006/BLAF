// (input\platform\input_WIN32.h) This file is part of BLAF Input module.
// Licensed under the MIT License. See LICENSE file in the project root for full.

#ifdef BLAF_TARGET_WINDOWS

#include <input/input.h>
#include <logger/logger.h>
#include <Windows.h>

#include <Xinput.h>
#pragma comment(lib, "XInput.lib")

namespace BLAF
{
	Input::KeyboardInputMap Input::mKeyboard;
	float Input::mMouseDeltaX, Input::mMouseDeltaY;
	int32_t Input::mMouseX, Input::mMouseY;
	int32_t Input::mMouseRelX, Input::mMouseRelY;
	float Input::mWheel;

	// Register raw keyboard input
	bool RegisterKeyboard(HWND hwnd)
	{
		RAWINPUTDEVICE rid = {};
		rid.usUsagePage = 0x01;
		rid.usUsage = 0x06;
		rid.dwFlags = RIDEV_INPUTSINK;
		rid.hwndTarget = hwnd;

		return RegisterRawInputDevices(&rid, 1, sizeof(rid));
	}

	// Register raw mouse input
	bool RegisterMouse(HWND hwnd)
	{
		RAWINPUTDEVICE rid = {};
		rid.usUsagePage = 0x01;
		rid.usUsage = 0x02;
		rid.dwFlags = RIDEV_INPUTSINK;
		rid.hwndTarget = hwnd;

		return RegisterRawInputDevices(&rid, 1, sizeof(rid));
	}

	void Input::UpdateKeyboardInput()
	{
		
	}

	void Input::UpdateMouseInput()
	{
		mMouseDeltaX = 0;
		mMouseDeltaY = 0;
	}

	void Input::UpdateGamepadInput()
	{
		uint32_t dwResult;
		for (uint8_t i = 0; i < XUSER_MAX_COUNT; i++)
		{
			XINPUT_STATE state;
			ZeroMemory(&state, sizeof(XINPUT_STATE));

			dwResult = XInputGetState(i, &state);
			mGamepads[i] = (dwResult == ERROR_SUCCESS);
		}
	}


	Input::Input()
	{
		mMouseDeltaX, mMouseDeltaY,
		mWheel = 0.0f;

		mMouseX, mMouseY,
		mMouseRelX, mMouseRelY = 0;

		mGamepads[0] = false;
		mGamepads[1] = false;
		mGamepads[2] = false;
		mGamepads[3] = false;
	}

	bool Input::Initialize(void* nativeWindow)
	{
		if (!RegisterKeyboard(static_cast<HWND>(nativeWindow)))
		{
			Log_ERROR("(WIN32) Failed to register keyboard input!");
			return false;
		}
			

		if (!RegisterMouse(static_cast<HWND>(nativeWindow)))
		{
			Log_ERROR("(WIN32) Failed to register mouse input!");
			return false;
		}
		
		// Get mouse position
		POINT cursorPoint;
		GetCursorPos(&cursorPoint);
		mMouseX = cursorPoint.x;
		mMouseY = cursorPoint.y;

		UpdateGamepadInput();

		Log_INFO("(WIN32) Input manager was initialized successfully!");
		return true;
	}

	void Input::Deinitialize()
	{

	}

	void Input::InputHandling(void* parameter)
	{
		// Convert platform dependent parameter to Win32API's LPARAM
		LPARAM windowParam = reinterpret_cast<LPARAM>(parameter);

		// --Keyboard--
		UINT kb_dwSize = 0;
		GetRawInputData((HRAWINPUT)windowParam, RID_INPUT, nullptr, &kb_dwSize, sizeof(RAWINPUTHEADER));
		
		if (kb_dwSize > 0)
		{
			std::vector<BYTE> lpb(kb_dwSize);
		
			if (GetRawInputData((HRAWINPUT)windowParam, RID_INPUT, lpb.data(), &kb_dwSize, sizeof(RAWINPUTHEADER)) == kb_dwSize)
			{
				RAWINPUT* raw = reinterpret_cast<RAWINPUT*>(lpb.data());
				if (raw->header.dwType == RIM_TYPEKEYBOARD)
				{
					USHORT scanCode = raw->data.keyboard.MakeCode;
					USHORT flags = raw->data.keyboard.Flags;
					USHORT vKey = raw->data.keyboard.VKey;
		
					bool isKeyUp = (flags & RI_KEY_BREAK) != 0;
					bool isKeyDown = (flags & RI_KEY_BREAK) == 0;
					bool isE0 = (flags & RI_KEY_E0) != 0;
					bool isE1 = (flags & RI_KEY_E1) != 0;
		
					KeyCodes kc = ConvertScanCodeToKeyCodes(scanCode, isE0, isE1);
					if (kc != KeyCodes::Undefined)
					{
						if (isKeyUp)
						{
							//Log_LOG("RELEASED: " + GetKeyCodeString(kc));
							mKeyboard.keys[static_cast<int>(kc)].isPressed = false;
							mKeyboard.keys[static_cast<int>(kc)].wasPressed = false;
						}
						if (isKeyDown)
						{
							//Log_LOG("PRESSED:  " + GetKeyCodeString(kc));
							mKeyboard.keys[static_cast<int>(kc)].isPressed = true;
							mKeyboard.keys[static_cast<int>(kc)].wasReleased = false;
							
						}
					}
				}
			}
		}

		// --Mouse--
		UINT ms_dwSize = 0;
		GetRawInputData((HRAWINPUT)windowParam, RID_INPUT, nullptr, &ms_dwSize, sizeof(RAWINPUTHEADER));

		if (ms_dwSize > 0)
		{
			std::vector<BYTE> ms_lpb(ms_dwSize);

			if (GetRawInputData((HRAWINPUT)windowParam, RID_INPUT, ms_lpb.data(), &ms_dwSize, sizeof(RAWINPUTHEADER)) == ms_dwSize)
			{
				RAWINPUT* msRaw = reinterpret_cast<RAWINPUT*>(ms_lpb.data());
				if (msRaw->header.dwType == RIM_TYPEMOUSE)
				{
					USHORT buttonFlags = msRaw->data.mouse.usButtonFlags;
					USHORT flags = msRaw->data.mouse.usFlags;
					USHORT buttonData = msRaw->data.mouse.usButtonData;
					LONG lastX = msRaw->data.mouse.lLastX;
					LONG lastY = msRaw->data.mouse.lLastY;
					
					bool isMouse1Up = (buttonFlags & RI_MOUSE_LEFT_BUTTON_UP);
					bool isMouse1Down = (buttonFlags & RI_MOUSE_LEFT_BUTTON_DOWN);

					bool isMouse2Up = (buttonFlags & RI_MOUSE_RIGHT_BUTTON_UP);
					bool isMouse2Down = (buttonFlags & RI_MOUSE_RIGHT_BUTTON_DOWN);

					bool isMouse3Up = (buttonFlags & RI_MOUSE_MIDDLE_BUTTON_UP);
					bool isMouse3Down = (buttonFlags & RI_MOUSE_MIDDLE_BUTTON_DOWN);

					bool isMouse4Up = (buttonFlags & RI_MOUSE_BUTTON_4_UP);
					bool isMouse4Down = (buttonFlags & RI_MOUSE_BUTTON_4_DOWN);

					bool isMouse5Up = (buttonFlags & RI_MOUSE_BUTTON_5_UP);
					bool isMouse5Down = (buttonFlags & RI_MOUSE_BUTTON_5_DOWN);

					if (buttonFlags & RI_MOUSE_WHEEL)
					{
						SHORT wheelDelta = (SHORT)buttonData;
						mWheel = -wheelDelta / 10.0f;
						std::cout << mWheel << std::endl;
					}

					mMouseDeltaX = lastX/10.0f;
					mMouseDeltaY = lastY/10.0f;

				}
			}
		}
	}

	void  Input::MousePositionHandling(float absoluteX, float absoluteY, float relativeX, float relativeY)
	{
		mMouseX = absoluteX;
		mMouseY = absoluteY;

		mMouseRelX = relativeX;
		mMouseRelY = relativeY;
	}

	void Input::BeginFrame()
	{
		
	}

	void Input::EndFrame()
	{
		UpdateMouseInput();
	}

	void Input::Update(float DeltaTime)
	{
		UpdateGamepadInput();
		
	}

	KeyState Input::GetKeyState(KeyCodes keyCode)
	{
		return mKeyboard.keys[static_cast<int>(keyCode)];
	}

	bool Input::OnKeyPressed(KeyCodes keyCode)
	{
		if ((!mKeyboard.keys[static_cast<int>(keyCode)].wasPressed)
			&&
			(mKeyboard.keys[static_cast<int>(keyCode)].isPressed))
		{
			mKeyboard.keys[static_cast<int>(keyCode)].wasPressed = true;
			return true;
		}
		return false;
	}

	bool Input::OnKeyReleased(KeyCodes keyCode)
	{
		if ((!mKeyboard.keys[static_cast<int>(keyCode)].wasReleased)
			&&
			(!mKeyboard.keys[static_cast<int>(keyCode)].isPressed))
		{
			mKeyboard.keys[static_cast<int>(keyCode)].wasReleased = true;
			return true;
		}
		return false;
	}

	bool Input::IsKeyHolding(KeyCodes keyCode)
	{
		return mKeyboard.keys[static_cast<int>(keyCode)].isPressed;
	}

	int32_t Input::GetMouseX() { return mMouseX; }

	int32_t Input::GetMouseY() { return mMouseY; }

	void Input::SetMouseX(int32_t newX)
	{
		SetCursorPos(newX, mMouseY);
		mMouseX = newX;
	}

	void Input::SetMouseY(int32_t newY)
	{
		SetCursorPos(mMouseX, newY);
		mMouseY = newY;
	}

	void Input::SetMousePosition(int32_t newX, int32_t newY)
	{
		SetCursorPos(newX, newY);
		mMouseX = newX;	mMouseY = newY;
	}

	float Input::GetMouseDeltaX() { return mMouseDeltaX; }

	float Input::GetMouseDeltaY() { return mMouseDeltaY; }
	
}

#endif
