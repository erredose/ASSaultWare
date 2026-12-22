#include "HookManager.hpp"
#include "Hooks/Hooks.hpp"

#include "../Systems/LogSystem/LogSystem.hpp"

#include "../ExternalLibraries/MinHook/MinHook.h"

bool HookManager::Initialize() noexcept
{
	const auto initStatus = MH_Initialize();
	LogSystem::Assert(
		initStatus == MH_OK,
		"Failed to init minhook!",
		true
	);

	const bool renderStatus = Hooks::CreateRenderHooks();
	LogSystem::Assert(
		renderStatus,
		"Failed to create render hooks!",
		true
	);

	const bool sAimStatus = Hooks::CreateSilentAimHooks();
	LogSystem::Assert(
		sAimStatus,
		"Failed to create Silent Aim hooks!",
		true
	);

	const bool chamsStatus = Hooks::CreateChamsHooks();
	LogSystem::Assert(
		chamsStatus,
		"Failed to create chams hooks!",
		true
	);

	const auto enableStatus = MH_EnableHook(MH_ALL_HOOKS);
	LogSystem::Assert(
		enableStatus == MH_OK,
		"Failed to enable all hooks!",
		true
	);

	LogSystem::Info("Hooks initialized successfully!");
	return true;
}