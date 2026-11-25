// (window\platform\window_WIN32.cpp) This file is part of BLAF Core module.
// Licensed under the MIT License. See LICENSE file in the project root for full.

#ifdef BLAF_TARGET_WINDOWS

#include <window/window.h>
#include <Windows.h>
#include <windowsx.h>
#include <logger/logger.h>

namespace BLAF
{
	Input* globalInputPointer = nullptr;
	long windowFlags;
	int16_t relativeMouseX, relativeMouseY = 0;
	
	int16_t windowX, windowY = 0;
	DefaultCursors cursorToChange;
	bool wasFocused = false;
	bool updateData = false;

	// Convert std::string to wstring (LPCWSTR)
	std::wstring UTF8toUTF16(const std::string& str)
	{
		if (str.empty()) return {};

		int size = MultiByteToWideChar(
			CP_UTF8, MB_ERR_INVALID_CHARS,
			str.c_str(),
			-1, nullptr, 0
		);

		if (size <= 0) return {};

		std::wstring result(size, L'\0');

		MultiByteToWideChar(
			CP_UTF8, MB_ERR_INVALID_CHARS,
			str.c_str(),
			-1, result.data(), size
		);

		result.pop_back();
		return result;
	};
	
	//void ChangeCursor(DefaultCursors cursor)
	void ChangeCursor(DefaultCursors cursor)
	{
		switch (cursor)
		{
		case DefaultCursors::Arrow:
			SetCursor(LoadCursorW(NULL, IDC_ARROW));
			break;
		case DefaultCursors::Ibeam:
			SetCursor(LoadCursorW(NULL, IDC_IBEAM));
			break;
		case DefaultCursors::Wait:
			SetCursor(LoadCursorW(NULL, IDC_WAIT));
			break;
		case DefaultCursors::Cross:
			SetCursor(LoadCursorW(NULL, IDC_CROSS));
			break;
		case DefaultCursors::UpArrow:
			SetCursor(LoadCursorW(NULL, IDC_UPARROW));
			break;
		case DefaultCursors::ResizeNWSE:
			SetCursor(LoadCursorW(NULL, IDC_SIZENWSE));
			break;
		case DefaultCursors::ResizeNESW:
			SetCursor(LoadCursorW(NULL, IDC_SIZENESW));
			break;
		case DefaultCursors::ResizeHorizontal:
			SetCursor(LoadCursorW(NULL, IDC_SIZEWE));
			break;
		case DefaultCursors::ResizeVertical:
			SetCursor(LoadCursorW(NULL, IDC_SIZENS));
			break;
		case DefaultCursors::Move:
			SetCursor(LoadCursorW(NULL, IDC_SIZEALL));
			break;
		case DefaultCursors::Denied:
			SetCursor(LoadCursorW(NULL, IDC_NO));
			break;
		case DefaultCursors::Hand:
			SetCursor(LoadCursorW(NULL, IDC_HAND));
			break;
		case DefaultCursors::Loading:
			SetCursor(LoadCursorW(NULL, IDC_APPSTARTING));
			break;
		case DefaultCursors::Help:
			SetCursor(LoadCursorW(NULL, IDC_HELP));
			break;
		case DefaultCursors::Pin:
			SetCursor(LoadCursorW(NULL, IDC_PIN));
			break;
		case DefaultCursors::Person:
			SetCursor(LoadCursorW(NULL, IDC_PERSON));
			break;
		default:
			SetCursor(LoadCursorW(NULL, IDC_ARROW));
			break;
		}
	}

	void UpdateMouseLock(bool shouldBeEnabled, int32_t left, int32_t top, int32_t right, int32_t bottom)
	{
		if (shouldBeEnabled)
		{
			RECT windowRect = {
				left,
				top,
				right,
				bottom };
			ClipCursor(&windowRect);
		}
		else
		{
			ClipCursor(NULL);
		}
	}


	// --Monitors detection--

	struct MonitorDetect
	{
		HMONITOR target;
		int8_t index = -1;
		int8_t current = 0;
	};

	BOOL CALLBACK MonitorEnumProc(
		HMONITOR hMonitor,
		HDC,
		LPRECT,
		LPARAM data
	)
	{
		auto* detect = reinterpret_cast<MonitorDetect*>(data);

		if (hMonitor == detect->target)
		{
			detect->index = detect->current;
			return false;
		}

		++detect->current;
		return true;
	}

	uint8_t GetMonitorIndex(HWND hWnd)
	{
		HMONITOR target = MonitorFromWindow(
			hWnd, MONITOR_DEFAULTTONEAREST
		);

		if (!target) return -1;

		MonitorDetect detect{ target };

		EnumDisplayMonitors(
			nullptr,
			nullptr,
			MonitorEnumProc,
			reinterpret_cast<LPARAM>(&detect)
		);

		return detect.index;
	}


	// Win32API message operations
	LRESULT CALLBACK MessageHandling(HWND hWnd, UINT msg, WPARAM wp, LPARAM lp)
	{
		switch (msg)
		{
		// Window created.
		case WM_CREATE:
			break;

		// Window destroyed. (Closed)
		case WM_DESTROY:
			Log_INFO("(WIN32) Window destroyed!");
			PostQuitMessage(0);
			break;

		// Window closed.
		case WM_CLOSE:
			DestroyWindow(hWnd);
			break;

		// Window moved.
		case WM_MOVE:
			windowX = LOWORD(lp);
			windowY = HIWORD(lp);
			updateData = true;
			break;

		// Raw input update.
		case WM_INPUT:
		{
			if (globalInputPointer)
			{
				globalInputPointer->InputHandling(reinterpret_cast<void*>(lp));
				POINT mousePoint;
				GetCursorPos(&mousePoint);
				globalInputPointer->MousePositionHandling(mousePoint.x, mousePoint.y, relativeMouseX, relativeMouseY);
			}
			break;
		}

		case WM_SETFOCUS:
			//Log_LOG("SET FOCUS message.");
			wasFocused = true;
			updateData = true;
			break;

		case WM_KILLFOCUS:
			//Log_LOG("KILL FOCUS message.");
			wasFocused = false;
			updateData = true;
			ClipCursor(NULL);
			break;

		// Mouse moved.
		case WM_MOUSEMOVE:
			relativeMouseX = GET_X_LPARAM(lp);
			relativeMouseY = GET_Y_LPARAM(lp);
			break;

		case WM_SETCURSOR:
			if (LOWORD(lp) == HTCLIENT)
			{
				ChangeCursor(cursorToChange);
			}
			break;

		//default: return DefWindowProc(hWnd, msg, wp, lp);
		}
		return DefWindowProc(hWnd, msg, wp, lp);
	}

	// Get WIN32 native window
	HWND GetPrivateNativeWindow(void* window)
	{
		return static_cast<HWND>(window);
	}


	// --Window--

	Window::Window(
		const std::string& title,
		uint32_t width,
		uint32_t height,
		uint32_t x,
		uint32_t y,
		Input* input)
	{
		mProperties.title = title;
		mProperties.x = x;
		mProperties.y = y;
		mProperties.width = width;
		mProperties.height = height;

		mProperties.disableBorders = true;
		mProperties.disableMaximize = false;
		mProperties.disableMinimize = true;

		mCursor = DefaultCursors::Arrow;
		cursorToChange = mCursor;

		// Input manager
		mInputPointer = input;
		globalInputPointer = mInputPointer;

		// Creating window class
		WNDCLASS winclass{};
		//winclass.hIcon = LoadIcon(NULL, IDI_ASTERISK);
		//winclass.hCursor = LoadCursor(nullptr, IDC_ARROW);
		winclass.hInstance = GetModuleHandle(nullptr);
		winclass.lpfnWndProc = MessageHandling;
		winclass.lpszClassName = L"blafWndClass";

		if (!RegisterClass(&winclass))
		{
			Log_ERROR("(WIN32) Failed to register window class!");
			return;
		}

		// Window flags
		windowFlags = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU;
		if (mProperties.disableMaximize) { windowFlags = windowFlags | WS_MAXIMIZEBOX; }
		if (mProperties.disableMinimize) { windowFlags = windowFlags | WS_MINIMIZEBOX; }
		if (!mProperties.disableBorders) { windowFlags = windowFlags | WS_THICKFRAME; }

		// Converting window title
		std::wstring wideTitle = UTF8toUTF16(title);

		// Adjusting window size to client area (No one likes non-client area).
		RECT winRectAdjust = { 0, 0, mProperties.width, mProperties.height };
		AdjustWindowRect(&winRectAdjust, windowFlags, false);

		int32_t windowWidth = winRectAdjust.right - winRectAdjust.left;
		int32_t windowHeight = winRectAdjust.bottom - winRectAdjust.top;

		// Creating window
		HWND hWnd = CreateWindowW(
			winclass.lpszClassName,
			wideTitle.c_str(),
			windowFlags,
			mProperties.x,
			mProperties.y,
			windowWidth,
			windowHeight,
			NULL,
			NULL,
			winclass.hInstance,
			NULL
		);

		// Check window handle
		if (!hWnd)
		{
			Log_ERROR("(WIN32) Failed to create window!");
			return;
		}

		// Set native window
		mNativeWindow = hWnd;

		uint8_t monitorID = GetMonitorIndex(hWnd);
		mProperties.monitor = monitorID;

		ShowWindow(hWnd, SW_SHOW);

		Log_INFO("(WIN32) Window was created successfully!");
	}

	Window::~Window()
	{
		DestroyWindow(GetPrivateNativeWindow(mNativeWindow));
	}

	bool Window::Update()
	{
		MSG msg{};

		uint8_t monitorID = GetMonitorIndex(GetPrivateNativeWindow(mNativeWindow));
		mProperties.monitor = monitorID;

		if (updateData)
		{
			//ChangeCursor(mCursor);
			bHasFocus = wasFocused;
			if (!bHasFocus)
			{
				//ShowCursor(true);
			}
			else
			{
				//ShowCursor(bMouseShow);
				
				RECT winRectAdjust = { 0, 0, mProperties.width, mProperties.height };
				AdjustWindowRect(&winRectAdjust, windowFlags, false);
				mProperties.x = windowX + winRectAdjust.left;
				mProperties.y = windowY + winRectAdjust.top;
				UpdateMouseLock(bMouseLock,
					mProperties.x - winRectAdjust.left,
					mProperties.y - winRectAdjust.top,
					mProperties.x + winRectAdjust.right,
					mProperties.y + mProperties.height);
			}
			
			updateData = false;
		}

		while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE))
		{
			if (msg.message == WM_QUIT)
			{
				return false;
			}

			TranslateMessage(&msg);
			DispatchMessage(&msg);
		}
		
		return true;
	}

	void Window::SetPositionX(uint32_t x)
	{
		mProperties.x = x;
		SetWindowPos(
			GetPrivateNativeWindow(mNativeWindow),
			nullptr,
			x,
			GetPositionY(),
			0, 0,
			SWP_NOSIZE | SWP_NOZORDER
		);
	}

	void Window::SetPositionY(uint32_t y)
	{
		mProperties.y = y;
		SetWindowPos(
			GetPrivateNativeWindow(mNativeWindow),
			nullptr,
			GetPositionY(),
			y,
			0, 0,
			SWP_NOSIZE | SWP_NOZORDER
		);
	}

	void Window::SetPosition(uint32_t x, uint32_t y)
	{
		mProperties.x = x;
		mProperties.y = y;
		SetWindowPos(
			GetPrivateNativeWindow(mNativeWindow),
			nullptr,
			x,
			y,
			0, 0,
			SWP_NOSIZE | SWP_NOZORDER
		);
	}

	void Window::SetWidth(uint32_t width)
	{
		mProperties.width = width;

		// Adjusting window size to client area... again.
		RECT winRectAdjust = { 0, 0, mProperties.width, mProperties.height };
		AdjustWindowRect(&winRectAdjust, windowFlags, false);

		int32_t windowWidth = winRectAdjust.right - winRectAdjust.left;

		SetWindowPos(
			GetPrivateNativeWindow(mNativeWindow),
			nullptr,
			0, 0,
			windowWidth,
			GetHeight(),
			SWP_NOMOVE | SWP_NOZORDER
		);
	}

	void Window::SetHeight(uint32_t height)
	{
		mProperties.height = height;

		// Adjusting window size to client area... and again.
		RECT winRectAdjust = { 0, 0, mProperties.width, mProperties.height };
		AdjustWindowRect(&winRectAdjust, windowFlags, false);

		int32_t windowHeight = winRectAdjust.bottom - winRectAdjust.top;

		SetWindowPos(
			GetPrivateNativeWindow(mNativeWindow),
			nullptr,
			0, 0,
			GetWidth(),
			windowHeight,
			SWP_NOMOVE | SWP_NOZORDER
		);
	}

	void Window::SetSize(uint32_t width, uint32_t height)
	{
		mProperties.width = width;
		mProperties.height = height;

		// Adjusting window size to client area... AND AGAIN!
		RECT winRectAdjust = { 0, 0, mProperties.width, mProperties.height };
		AdjustWindowRect(&winRectAdjust, windowFlags, false);

		int32_t windowWidth = winRectAdjust.right - winRectAdjust.left;
		int32_t windowHeight = winRectAdjust.bottom - winRectAdjust.top;

		SetWindowPos(
			GetPrivateNativeWindow(mNativeWindow),
			nullptr,
			0, 0,
			windowWidth,
			windowHeight,
			SWP_NOMOVE | SWP_NOZORDER
		);
	}

	void Window::SetFullscreenMonitor(uint8_t monitor)
	{
		mProperties.monitorFullscreen = monitor;
	}

	void Window::SetFullscreenMode(FullscreenMode mode)
	{
		mProperties.fullscreenMode = mode;
	}

	void Window::SetVsync(bool enabled)
	{
		mProperties.vsync = enabled;
	}

	void Window::SetCursor(DefaultCursors cursor)
	{
		//ChangeCursor(cursor);
		mCursor = cursor;
		cursorToChange = mCursor;
	}

	void Window::Focus()
	{
		SetFocus(GetPrivateNativeWindow(mNativeWindow));
	}

	bool Window::HasFocus()
	{
		return bHasFocus;
	}

	void Window::SetCursorVisible(bool visible)
	{
		bMouseShow = visible;
		ShowCursor(visible);
	}

	bool Window::IsCursorVisible()
	{
		return bMouseShow;
	}

	void Window::SetMouseLock(bool enabled)
	{
		bMouseLock = enabled;
		// Adjusting window size to client area AGAIN AGAIN AGAIN!!!
		RECT winRectAdjust = { 0, 0, mProperties.width, mProperties.height };
		AdjustWindowRect(&winRectAdjust, windowFlags, false);
		UpdateMouseLock(enabled,
			mProperties.x - winRectAdjust.left,
			mProperties.y - winRectAdjust.top,
			mProperties.x + winRectAdjust.right,
			mProperties.y + mProperties.height);
	}

	bool Window::IsMouseLocked()
	{
		return bMouseLock;
	}

}

#endif