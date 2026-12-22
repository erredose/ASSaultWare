#include <iostream>
#include <Windows.h>

#include "HookManager/HookManager.hpp"
#include "Systems/LogSystem/LogSystem.hpp"
#include "Globals.hpp"
#include "SDK/SDK.hpp"

#include "Systems/ThreadPool/ThreadPool.hpp"

#if !defined(_M_IX86)
#error Assault cube is an 32 bit game, cant compile in 64 bit.
#endif


DWORD WINAPI Main(LPVOID lpParam)
{
	LogSystem::Initialize();
	LogSystem::Info("------------------- ASSaultWare -------------------");

	Globals::Init();
	SDK::Init();

	const auto hookStatus = HookManager::Initialize();
	LogSystem::Assert(hookStatus, "Failed to init hooks!", true);

	ThreadPool::StartAll();
	LogSystem::Info("Startup thread finished execution.");

	return 0;
}

BOOL APIENTRY DllMain(HMODULE hModule, DWORD reason_for_call, LPVOID lpReserved)
{
	if (reason_for_call != DLL_PROCESS_ATTACH)
		return TRUE;

	const auto hThread = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)Main, NULL, 0, NULL);
	if (!hThread)
		return FALSE;

	return TRUE;
}

