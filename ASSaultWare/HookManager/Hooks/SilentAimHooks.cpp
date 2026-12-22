#include "Hooks.hpp"
#include "../../SDK/SDK.hpp"
#include "../../Systems/LogSystem/LogSystem.hpp"
#include "../../Globals.hpp"
#include "../../ExternalLibraries/MinHook/MinHook.h"
#include "../../Features/Aimbot.hpp"

extern SDK::Player* g_LocalPlr;

using preAimPointDecided_t = int(__cdecl*)(int a2);
preAimPointDecided_t oPreAimPointDecided = nullptr;

int __cdecl preAimPointDecided_hk(int a2)
{
	if (g_LocalPlr != nullptr)
		if (g_LocalPlr->GetIsShooting())
			Aimbot::OnPreGunFired();

	return oPreAimPointDecided(a2);
}

bool Hooks::CreateSilentAimHooks() noexcept
{
	void* fn = reinterpret_cast<void*>(Globals::gameModuleBase + 0x560E0);
	const auto status = MH_CreateHook(fn, preAimPointDecided_hk, reinterpret_cast<void**>(&oPreAimPointDecided));

	return status == MH_OK;
}