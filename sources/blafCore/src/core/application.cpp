// (core\application.cpp) This file is part of BLAF Core module.
// Licensed under the MIT License. See LICENSE file in the project root for full.

#include "application.h"
#include "core.h"
#include <hardware/cpu.h>

#include <Windows.h>
//typedef HRESULT(CALLBACK* LPFNDLLFUNCl)(DWORD, UINT*);

namespace BLAF
{
	HMODULE hDLL;
	using CreateFunc = Renderer * (*)();

	//static Logger* gLogger = nullptr;

	Logger* Application::GetLogger()
	{
		//return gLogger;
		return logger;
	}

	Application::Application(LaunchArguments launchArgs,
		const std::string& pathToAssets,
		const std::string& pathToRenderers
	):mPathToAssets(pathToAssets), mPathToRenderers(pathToRenderers)
	{
		bRunning = false;

		// Initialize logger
		#ifdef _DEBUG
		if (!launchArgs.logFile)
		{
			logger = new Logger();
		}
		else
		{
			logger = new Logger(launchArgs.logFile_Value);
		}
		#else
		if (!launchArgs.logFile)
		{
			logger = new Logger("");
		}
		else
		{
			logger = new Logger(launchArgs.logFile_Value);
		}
		#endif
		logger->Log(LogLevel::Log, BLAF_InitializeString);
		
		logger->Log(LogLevel::Log, "Detected CPU: " + CPU::DetectVendor() + " " + CPU::DetectBrand());
		std::string detectedFeatures = "";
		if (CPU::DetectSSE()) { detectedFeatures.append(" SSE"); }
		if (CPU::DetectSSE2()) { detectedFeatures.append(" SSE2"); }
		if (CPU::DetectSSE3()) { detectedFeatures.append(" SSE3"); }
		if (CPU::DetectSSSE3()) { detectedFeatures.append(" SSSE3"); }
		if (CPU::DetectSSE41()) { detectedFeatures.append(" SSE4.1"); }
		if (CPU::DetectSSE42()) { detectedFeatures.append(" SSE4.2"); }
		logger->Log(LogLevel::Log, "CPU features:" + detectedFeatures);

		// Create input manager
		mInput = new Input(false);
		// Initialize window manager
		mWindowManager = new Window("BLAF", 1280, 720, 640, 360, mInput);

		
		// TEMP!
		// TODO: Move renderer linking logic to a separate, convenient and cross-platform class!

		std::string finalRendererPath = mPathToRenderers + "\\blafRender_DX11.dll";

		int size_needed = MultiByteToWideChar(CP_UTF8, 0, &finalRendererPath[0], (int)finalRendererPath.size(), NULL, 0);
		std::wstring wstrTo(size_needed, 0);
		MultiByteToWideChar(CP_UTF8, 0, &finalRendererPath[0], (int)finalRendererPath.size(), &wstrTo[0], size_needed);

		hDLL = LoadLibrary(wstrTo.c_str());
		if (hDLL != NULL)
		{
			auto create = reinterpret_cast<CreateFunc>(GetProcAddress(hDLL, "CreateInstance"));
			mRenderer = create();
		}
		else
		{
			MessageBox(NULL, L"Renderer \"blafRender_DX11.dll\" wasn't found in \"platform\" directory! Application will be terminated!", L"BLAF initialization failure!", MB_OK | MB_ICONERROR);
			//return;
		}

		// TEMP!
		// TODO: Move renderer linking logic to a separate, convenient and cross-platform class!
		
	}

	Application::~Application()
	{
		logger->Log(LogLevel::Log, "Deinitializing...");
		
		// Deinitialize modules
		//delete renderer;
		delete mWindowManager;
		delete mInput;
		delete logger;
	}

	void Application::PostConstruct()
	{
	}

	void Application::Update()
	{
	}

	void Application::Render()
	{
	}

	void Application::Run()
	{
		bRunning = true;
		PostConstruct();
		mTimer->Initialize();
		mInput->Initialize(mWindowManager);
		mRenderer->Initialize(GetLogger());
		while (bRunning)
		{
			mTimer->Tick();
			bRunning = mWindowManager->Update();
			mInput->BeginFrame();
			mInput->Update(mTimer->DeltaTime());
			Update();
			mInput->EndFrame();

		}
		mTimer->Deinitialize();
		mInput->Deinitialize();
		mRenderer->Deinitialize();
	}

}
