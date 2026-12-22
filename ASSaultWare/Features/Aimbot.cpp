#include "Aimbot.hpp"
#include <cmath>
#include "../SDK/SDK.hpp"
#include "../Globals.hpp"
#include "Windows.h"
#include "../Systems/LogSystem/LogSystem.hpp"
#include "../Systems/SyncingSystem/SyncingSystem.hpp"

using namespace SDK;

extern PlayerSystem* g_PlayerSystem;
extern Player* g_LocalPlr;

Player* g_BestPlayer = nullptr;

Player* FindBestPlayer(bool doLOSCheck)
{
	float bestDist = 999999999999999999.f;
	Player* ret = nullptr;

	int i = g_PlayerSystem->playerCount - 1;
	for (; i >= 0; --i)
	{
		Player* currentPlr = g_PlayerSystem->players[i];

		int hp = currentPlr->GetHealth();
		if (hp > 100 || hp <= 0)
			continue;

		if (MatchConfig::Get()->IsMatchTeamBased() && currentPlr->GetTeam() == g_LocalPlr->GetTeam())
			continue;

		auto* currentPos = currentPlr->GetEyePosition();
		float currentDist = currentPos->sqrDistance(*g_LocalPlr->GetEyePosition());

		if (currentDist < bestDist)
		{
			bestDist = currentDist;
			ret = currentPlr;
		}
	}

	return ret;
}

void __fastcall SetPlayerViewAnglesCallback(void* pArg1, void* a2, void* a3, void* a4)
{
	const Vector3* newAngles = reinterpret_cast<const Vector3*>(pArg1);
	*g_LocalPlr->GetViewAngles() = *newAngles;
}

bool GetBestViewAngles(Vector3& outBestAngles, bool doLOSCheck)
{
	if (g_PlayerSystem == nullptr)
		return false;

	int hp = g_LocalPlr->GetHealth();
	if (hp <= 0 || hp > 100)
		return false;

	if (g_BestPlayer != nullptr)
	{
		if (int bestHp = g_BestPlayer->GetHealth(); bestHp > 100 || bestHp <= 0)
		{
			g_BestPlayer = nullptr;
			g_BestPlayer = FindBestPlayer(doLOSCheck);
			if (g_BestPlayer == nullptr)
				return false;
		}
	}
	else
	{
		g_BestPlayer = FindBestPlayer(doLOSCheck);
		if (g_BestPlayer == nullptr)
			return false;
	}


	outBestAngles = g_LocalPlr->GetEyePosition()->ToAngle(*g_BestPlayer->GetEyePosition());
	return true;
}

void Aimbot::OnPreGunFired() noexcept
{
	if (!Globals::cfg.Aimbot || Globals::cfg.Aimbot_Type != Silent_Aim)
		return;

	Vector3 bestAngles{};
	if (!GetBestViewAngles(bestAngles, true))
		return;

	*g_LocalPlr->GetViewAngles() = bestAngles;
}

void Aimbot::Tick() noexcept
{
	if (!Globals::cfg.Aimbot || Globals::cfg.Aimbot_Type != Aimlock)
		return;

	if (!(GetAsyncKeyState(VK_LCONTROL) & 0x8000)) // -> Make it configurable in the future
	{
		g_BestPlayer = nullptr;
		return;
	}

	static Vector3 bestAngles{};
	if (!GetBestViewAngles(bestAngles, true))
		return;

	SyncingSystem::ExecuteFunctionSynced(
		&SetPlayerViewAnglesCallback,
		&bestAngles,
		nullptr,
		nullptr,
		nullptr
	);
}