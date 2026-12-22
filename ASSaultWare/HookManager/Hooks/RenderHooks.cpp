#include "Hooks.hpp"

#include "../../Systems/LogSystem/LogSystem.hpp"
#include "../../ExternalLibraries/MinHook/MinHook.h"
#include "../../Features/Rendering.hpp"
#include "../../Systems/SyncingSystem/SyncingSystem.hpp"

#pragma region SwapBuffers Hook
using SwapBuffers_t = BOOL(WINAPI*)(HDC hdc);
SwapBuffers_t oSwapBuffers = nullptr;

static bool isInitialized = false;
BOOL WINAPI SwapBuffers_hk(HDC hdc)
{
	if (!isInitialized)
	{
		LogSystem::Info("Initializing ImGui...");
		Rendering::Init(hdc);
		LogSystem::Info("ImGui initialized successfully!");

		const auto wndProcStatus = Hooks::CreateWindowProcedureHooks(WindowFromDC(hdc));
		LogSystem::Assert(wndProcStatus, "Failed to create window procedure hooks!", true);
		LogSystem::Info("Window procedure hooks created successfully!");

		LogSystem::Info("oSwapBuffers: %p", oSwapBuffers);
		LogSystem::Info("Rendering first frame...");

		isInitialized = true;
	}

	Rendering::Render(hdc);
	SyncingSystem::Internal::OnGameFrame();
	return oSwapBuffers(hdc);
}
#pragma endregion

bool Hooks::CreateRenderHooks() noexcept
{
	const auto gdiModule = GetModuleHandleA("gdi32.dll"); // -> Hooking wglSwapBuffers doesnt work so we do ts
	LogSystem::Assert(gdiModule, "Failed to get gdi32.dll module handle!", true);

	const auto fn = GetProcAddress(gdiModule, "SwapBuffers");
	LogSystem::Assert(fn, "Failed to get SwapBuffers function address!", true);

	const auto hook1Status = MH_CreateHook(fn, SwapBuffers_hk, reinterpret_cast<void**>(&oSwapBuffers)) != MH_OK;
	LogSystem::Assert(hook1Status == MH_OK, "Failed to create hook for SwapBuffers!", true);



	const auto openglModule = GetModuleHandleA("OPENGL32.dll");
	LogSystem::Assert(openglModule, "Failed to get OPENGL32.dll module handle!", true);

	return true;
}