// (input\platform\input_WIN32.h) This file is part of BLAF Input module.
// Licensed under the MIT License. See LICENSE file in the project root for full.

#ifdef BLAF_TARGET_WINDOWS

#include <input/input.h>
#include <logger/logger.h>
#include <window/window.h>
#include <Windows.h>

#include <Xinput.h>
#pragma comment(lib, "XInput.lib")

namespace BLAF
{
	Input::KeyboardInputMap Input::mKeyboard;
	Input::MouseInputMap Input::mMouse;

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

	bool CanHandleInput(void* windowPointer, bool enabled)
	{
		Window* winCast = static_cast<Window*>(windowPointer);
		bool hasFocus = winCast->HasFocus();
		if (enabled)
		{
			return true;
		}
		else
		{
			return hasFocus;
		}
	}



	void Input::UpdateKeyboardInput()
	{
		
	}

	void Input::UpdateMouseInput()
	{
		mMouseDeltaX = 0;
		mMouseDeltaY = 0;
	}

	void Input::UpdateGamepadInput(float deltaTime)
	{
		if (deltaTime == 0.0f) return;

		uint32_t dwResult;
		for (uint8_t i = 0; i < XUSER_MAX_COUNT; i++)
		{
			XINPUT_STATE state;
			ZeroMemory(&state, sizeof(XINPUT_STATE));

			dwResult = XInputGetState(i, &state);

			// Is gamepad connected?
			if (mGamepads[i].connected = (dwResult == ERROR_SUCCESS))
			{
				// --Rumble/Vibration--

				XINPUT_VIBRATION xiv;
				xiv.wLeftMotorSpeed = UINT16_MAX * mRumbleLeftMotor;
				xiv.wRightMotorSpeed = UINT16_MAX * mRumbleRightMotor;
				XInputSetState(dwResult, &xiv);

				mRumbleLeftMotor = 0.0f;
				mRumbleRightMotor = 0.0f;

				for (int i = 0; i < mRumbles.size(); i++)
				{
					if (mRumbles[i].duration > 0.0f)
					{
						mRumbles[i].duration -= deltaTime;
						if (mRumbles[i].motorLeft > mRumbleLeftMotor)
						{
							mRumbleLeftMotor = mRumbles[i].motorLeft;
						}
						if (mRumbles[i].motorRight > mRumbleRightMotor)
						{
							mRumbleRightMotor = mRumbles[i].motorRight;
						}
					}
					else
					{
						mRumbles.erase(mRumbles.begin() + i);
						--i;
					}
				}


				// --Battery information--

				XINPUT_BATTERY_INFORMATION battInfo;
				XInputGetBatteryInformation(dwResult, XINPUT_DEVTYPE_GAMEPAD, &battInfo);
				switch (battInfo.BatteryLevel)
				{
				case BATTERY_LEVEL_EMPTY:
					mGamepads[i].battery = 0;
					break;
				case BATTERY_LEVEL_LOW:
					mGamepads[i].battery = 1;
					break;
				case BATTERY_LEVEL_MEDIUM:
					mGamepads[i].battery = 2;
					break;
				case BATTERY_LEVEL_FULL:
					mGamepads[i].battery = 3;
					break;
				default:
					mGamepads[i].battery = 3;
					break;
				}

				Log_LOG("Gamepad "+std::to_string(i)+": Battery charge level: "+std::to_string(mGamepads[i].battery), false);
			}
			else
			{
				mGamepads[i].type = GamepadTypes::XSeries;
				mGamepads[i].battery = 0;
			}
		}
	}


	Input::Input(bool handleInputWithoutFocus) :
		mMouseX(0), mMouseY(0), mMouseRelX(0), mMouseRelY(0),
		mMouseDeltaX(0.0f), mMouseDeltaY(0.0f), mWheel(0.0f),
		mGamepads{ {false, GamepadTypes::XSeries, 0} }, mRumbleLeftMotor(0.0f), mRumbleRightMotor(0.0f),
		bInputWithoutFocus(handleInputWithoutFocus), mWindowPointer(nullptr)
	{
		
	}

	bool Input::Initialize(void* windowPointer)
	{
		mWindowPointer = windowPointer;
		Window* winCast = static_cast<Window*>(mWindowPointer);
		void* window = winCast->GetNativeWindow();

		if (!RegisterKeyboard(static_cast<HWND>(window)))
		{
			Log_ERROR("(WIN32) Failed to register keyboard input!");
			return false;
		}
			
		
		if (!RegisterMouse(static_cast<HWND>(window)))
		{
			Log_ERROR("(WIN32) Failed to register mouse input!");
			return false;
		}
		
		// Get mouse position
		POINT cursorPoint;
		GetCursorPos(&cursorPoint);
		mMouseX = cursorPoint.x;
		mMouseY = cursorPoint.y;

		UpdateGamepadInput(0.0f);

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

					if (CanHandleInput(mWindowPointer, bInputWithoutFocus))
					{
						bool isMouse1Up = (buttonFlags & RI_MOUSE_LEFT_BUTTON_UP);
						bool isMouse1Down = (buttonFlags & RI_MOUSE_LEFT_BUTTON_DOWN);

						if (isMouse1Up)
						{
							mMouse.keys[static_cast<int>(MouseCodes::LeftButton)].isPressed = false;
							mMouse.keys[static_cast<int>(MouseCodes::LeftButton)].wasPressed = false;
						}
						if (isMouse1Down)
						{
							mMouse.keys[static_cast<int>(MouseCodes::LeftButton)].isPressed = true;
							mMouse.keys[static_cast<int>(MouseCodes::LeftButton)].wasReleased = false;
						}

						bool isMouse2Up = (buttonFlags & RI_MOUSE_RIGHT_BUTTON_UP);
						bool isMouse2Down = (buttonFlags & RI_MOUSE_RIGHT_BUTTON_DOWN);

						if (isMouse2Up)
						{
							mMouse.keys[static_cast<int>(MouseCodes::RightButton)].isPressed = false;
							mMouse.keys[static_cast<int>(MouseCodes::RightButton)].wasPressed = false;
						}
						if (isMouse2Down)
						{
							mMouse.keys[static_cast<int>(MouseCodes::RightButton)].isPressed = true;
							mMouse.keys[static_cast<int>(MouseCodes::RightButton)].wasReleased = false;
						}

						bool isMouse3Up = (buttonFlags & RI_MOUSE_MIDDLE_BUTTON_UP);
						bool isMouse3Down = (buttonFlags & RI_MOUSE_MIDDLE_BUTTON_DOWN);

						if (isMouse3Up)
						{
							mMouse.keys[static_cast<int>(MouseCodes::MiddleButton)].isPressed = false;
							mMouse.keys[static_cast<int>(MouseCodes::MiddleButton)].wasPressed = false;
						}
						if (isMouse3Down)
						{
							mMouse.keys[static_cast<int>(MouseCodes::MiddleButton)].isPressed = true;
							mMouse.keys[static_cast<int>(MouseCodes::MiddleButton)].wasReleased = false;
						}

						bool isMouse4Up = (buttonFlags & RI_MOUSE_BUTTON_4_UP);
						bool isMouse4Down = (buttonFlags & RI_MOUSE_BUTTON_4_DOWN);

						if (isMouse4Up)
						{
							mMouse.keys[static_cast<int>(MouseCodes::ExtraButton1)].isPressed = false;
							mMouse.keys[static_cast<int>(MouseCodes::ExtraButton1)].wasPressed = false;
						}
						if (isMouse4Down)
						{
							mMouse.keys[static_cast<int>(MouseCodes::ExtraButton1)].isPressed = true;
							mMouse.keys[static_cast<int>(MouseCodes::ExtraButton1)].wasReleased = false;
						}

						bool isMouse5Up = (buttonFlags & RI_MOUSE_BUTTON_5_UP);
						bool isMouse5Down = (buttonFlags & RI_MOUSE_BUTTON_5_DOWN);

						if (isMouse5Up)
						{
							mMouse.keys[static_cast<int>(MouseCodes::ExtraButton2)].isPressed = false;
							mMouse.keys[static_cast<int>(MouseCodes::ExtraButton2)].wasPressed = false;
						}
						if (isMouse5Down)
						{
							mMouse.keys[static_cast<int>(MouseCodes::ExtraButton2)].isPressed = true;
							mMouse.keys[static_cast<int>(MouseCodes::ExtraButton2)].wasReleased = false;
						}
					}

					if (buttonFlags & RI_MOUSE_WHEEL)
					{
						SHORT wheelDelta = (SHORT)buttonData;
						mWheel = -wheelDelta / 10.0f;
						//std::cout << mWheel << std::endl;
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

	void Input::Update(float deltaTime)
	{
		UpdateGamepadInput(deltaTime);
	}

	KeyState Input::GetKeyState(KeyCodes keyCode)
	{
		return mKeyboard.keys[static_cast<int>(keyCode)];
	}


	bool Input::OnKeyPressed(KeyCodes keyCode)
	{
		if (CanHandleInput(mWindowPointer, bInputWithoutFocus))
		{
			if ((!mKeyboard.keys[static_cast<int>(keyCode)].wasPressed)
				&&
				(mKeyboard.keys[static_cast<int>(keyCode)].isPressed))
			{
				mKeyboard.keys[static_cast<int>(keyCode)].wasPressed = true;
				return true;
			}
		}
		return false;
	}

	bool Input::OnKeyReleased(KeyCodes keyCode)
	{
		if (CanHandleInput(mWindowPointer, bInputWithoutFocus))
		{
			if ((!mKeyboard.keys[static_cast<int>(keyCode)].wasReleased)
				&&
				(!mKeyboard.keys[static_cast<int>(keyCode)].isPressed))
			{
				mKeyboard.keys[static_cast<int>(keyCode)].wasReleased = true;
				return true;
			}
		}
		return false;
	}

	bool Input::IsKeyHolding(KeyCodes keyCode)
	{
		if (CanHandleInput(mWindowPointer, bInputWithoutFocus))
		{
			return mKeyboard.keys[static_cast<int>(keyCode)].isPressed;
		}
		return false;
	}

	bool Input::OnMouseButtonPressed(MouseCodes mouseCode)
	{
		if (CanHandleInput(mWindowPointer, bInputWithoutFocus))
		{
			if ((!mMouse.keys[static_cast<int>(mouseCode)].wasPressed)
				&&
				(mMouse.keys[static_cast<int>(mouseCode)].isPressed))
			{
				mMouse.keys[static_cast<int>(mouseCode)].wasPressed = true;
				return true;
			}
		}
		return false;
	}

	bool Input::OnMouseButtonReleased(MouseCodes mouseCode)
	{
		if (CanHandleInput(mWindowPointer, bInputWithoutFocus))
		{
			if ((!mMouse.keys[static_cast<int>(mouseCode)].wasReleased)
				&&
				(!mMouse.keys[static_cast<int>(mouseCode)].isPressed))
			{
				mMouse.keys[static_cast<int>(mouseCode)].wasReleased = true;
				return true;
			}
		}
		return false;
	}

	bool Input::IsMouseButtonHolding(MouseCodes mouseCode)
	{
		if (CanHandleInput(mWindowPointer, bInputWithoutFocus))
		{
			return mMouse.keys[static_cast<int>(mouseCode)].isPressed;
		}
		return false;
	}


	int32_t Input::GetMouseX() { return mMouseX; }

	int32_t Input::GetMouseY() { return mMouseY; }

	int32_t Input::GetMouseRelativeX() { return mMouseRelX; }

	int32_t Input::GetMouseRelativeY() { return mMouseRelY; }
	
	float Input::GetMouseDeltaX() { return mMouseDeltaX; }

	float Input::GetMouseDeltaY() { return mMouseDeltaY; }
	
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

	void Input::AppendRumble(float duration, float motorLeft, float motorRight)
	{
		Rumble rumble{ duration, std::clamp(motorLeft, 0.0f, 1.0f), std::clamp(motorRight, 0.0f, 1.0f) };
		mRumbles.push_back(rumble);
	}

	void Input::ClearRumble()
	{
		mRumbles.clear();
	}

}

#endif
