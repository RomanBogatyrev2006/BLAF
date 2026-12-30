// (render_DX11\render.h) This file is part of BLAF DirectX 11 Renderer module.
// Licensed under the MIT License. See LICENSE file in the project root for full.

#ifndef BLAFRENDER_DX11_RENDER_RENDER_H
#define BLAFRENDER_DX11_RENDER_RENDER_H

#include <render/render.h>
#include <core/application.h>
#include <d3d11.h>

#pragma comment(lib, "d3d11.lib")
#include <wrl.h>

namespace BLAF
{
	class Renderer_DX11 : public Renderer
	{
	public:
		virtual bool Initialize(Logger* logger) override;

		virtual void Deinitialize() override;

		virtual void Render() override;

		virtual bool IsInitialized() override { return bIsInitialized; }

	private:
		bool bIsInitialized = false;

		Logger* mLogger = nullptr;
		
		Renderer_DX11& operator = (const Renderer_DX11&) = delete;
		Renderer_DX11& operator = (Renderer_DX11&&) = delete;
		
		Microsoft::WRL::ComPtr<ID3D11Device> mRenderDevice{};
		Microsoft::WRL::ComPtr<ID3D11DeviceContext> mRenderContext{};
	};

	extern "C" __declspec(dllexport) Renderer* CreateInstance()
	{
		return new Renderer_DX11();
	}

}

#endif