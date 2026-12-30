// (render_DX11\render.cpp) This file is part of BLAF DirectX 11 Renderer module.
// Licensed under the MIT License. See LICENSE file in the project root for full.

#include "render.h"
#include <logger/logger.h>

namespace BLAF
{
	bool Renderer_DX11::Initialize(Logger* logger)
	{
		if (logger) { mLogger = logger; }
		else
		{
			MessageBox(NULL, L"Failed to pass application's logger to DirectX11 renderer!", L"DirectX 11 initialization failure!", MB_OK | MB_ICONERROR);
			return bIsInitialized;
		}

		D3D_FEATURE_LEVEL featureLevel{};

		UINT deviceFlags{};
#ifdef _DEBUG
		deviceFlags |= D3D11_CREATE_DEVICE_DEBUG;
#endif
		HRESULT hResult = D3D11CreateDevice(
			NULL,
			D3D_DRIVER_TYPE_HARDWARE,
			NULL,
			deviceFlags,
			NULL,
			0,
			D3D11_SDK_VERSION,
			&mRenderDevice,
			&featureLevel,
			&mRenderContext
		);
		
		if (FAILED(hResult))
		{
			if (mLogger)
				mLogger->Log(LogLevel::Fatal, "(Direct3D 11) Renderer initialization failed!", true);
			return bIsInitialized;
		}

		bIsInitialized = true;
		
		if (mLogger)
			mLogger->Log(LogLevel::Info, "(Direct3D 11) Renderer initialization complete!", true);
		return bIsInitialized;
	}
	
	void Renderer_DX11::Deinitialize()
	{
		bIsInitialized = false;

		if (mLogger)
			mLogger->Log(LogLevel::Info, "(Direct3D 11) Renderer deinitialized!", true);
		delete this;
	}
	
	void Renderer_DX11::Render()
	{

	}
}