#include "Hooks.hpp"
#include "../../ExternalLibraries/MinHook/MinHook.h"
#include "../../Systems/LogSystem/LogSystem.hpp"
#include "../../Globals.hpp"
#include "../../SDK/SDK.hpp"
#include <Windows.h>
#include "gl/GL.h"
#include <unordered_set>

extern SDK::Player* g_LocalPlr;
extern SDK::PlayerSystem* g_PlayerSystem;

using glDrawRangeElementsEXT_t = void (__stdcall*)(
	unsigned int mode, 
	unsigned int start,
	unsigned int end, 
	int count, 
	unsigned int type, 
	const void* indices
);
glDrawRangeElementsEXT_t original_glDrawRangeElementsEXT = nullptr;

bool g_ChamsFlag = false;
std::unordered_set<int> playerTextures{};
void TryAddPlayerTexture(int count)
{
	if (count != 60)
		return;

	int texture{};
	glGetIntegerv(GL_TEXTURE_BINDING_2D, &texture);

	playerTextures.insert(texture);
}
bool ShouldDrawChams()
{
	if (!Globals::cfg.ESP_Chams)
		return false;

	if (!g_ChamsFlag)
		return false;

	int texture{};
	glGetIntegerv(GL_TEXTURE_BINDING_2D, &texture);
	if (!playerTextures.contains(texture))
		return false;

	return true;
}

void __stdcall glDrawRangeElementsEXT_hk(
	unsigned int mode,
	unsigned int start,
	unsigned int end,
	int count,
	unsigned int type,
	const void* indices
)
{
	TryAddPlayerTexture(count);

	if (!ShouldDrawChams())
	{
		original_glDrawRangeElementsEXT(mode, start, end, count, type, indices);
		return;
	}
	
	/*LogSystem::Info("glDrawRangeElementsEXT called - mode: %u, start: %u, end: %u, count: %d, type: %u, indices: %p",
		mode, start, end, count, type, indices);*/

	GLboolean oldDepthMask{};
	glGetBooleanv(GL_DEPTH_WRITEMASK, &oldDepthMask);
	int oldDepthFunc{};
	glGetIntegerv(GL_DEPTH_FUNC, &oldDepthFunc);
	int oldLighting{};
	glGetIntegerv(GL_LIGHTING, &oldLighting);

	glEnable(GL_DEPTH_TEST);
	glDepthFunc(GL_GREATER);
	glDepthMask(GL_FALSE);

	glDisable(GL_TEXTURE_2D);
	glDisable(GL_LIGHTING);

	glColor3f(0.0f, 0.0f, 0.0f); 
	original_glDrawRangeElementsEXT(mode, start, end, count, type, indices);

	glDepthFunc(GL_LEQUAL);
	glDepthMask(GL_FALSE);

	glColor3f(1.0f, 1.0f, 1.0f);
	original_glDrawRangeElementsEXT(mode, start, end, count, type, indices);

	glDepthMask(oldDepthMask);
	glDepthFunc(oldDepthFunc);
	glEnable(GL_TEXTURE_2D);
	glEnable(oldLighting);
}

using drawModel_t = void(__fastcall*)(
	void* model, 
	void* edxDummy, 
	int a2, 
	unsigned int a3, 
	SDK::Vector2 a4, 
	SDK::Vector3* a5, 
	int a6, 
	int a7, 
	int a8, 
	int a9, 
	void* a10, 
	float a11
);
drawModel_t original_drawModel = nullptr;

SDK::Player* GetPlayerByPosition(SDK::Vector3* pos)
{
	if (!g_PlayerSystem)
		return nullptr;

	for (int i = 0; i < g_PlayerSystem->playerCount; ++i)
	{
		auto plr = g_PlayerSystem->players[i];

		auto plrPos = plr->GetPosition();
		if (plrPos->distance(*pos) < 0.1f)
			return plr;
	}
	return nullptr;
}

bool CheckPlayerEligibleForChams(SDK::Player* plr)
{
	if (!g_PlayerSystem)
		return false;
	if (plr == g_LocalPlr)
		return false;
	if (plr->GetHealth() <= 0 || plr->GetHealth() > 100)
		return false;
	if (SDK::MatchConfig::Get()->IsMatchTeamBased() && plr->GetTeam() == g_LocalPlr->GetTeam())
		return false;

	return true;
}

void __fastcall drawModel_hk(
	void* model, 
	void* edxDummy, 
	int a2, 
	unsigned int a3, 
	SDK::Vector2 a4, 
	SDK::Vector3* pos, 
	int a6, 
	int a7, 
	int a8, 
	int a9, 
	void* a10, 
	float a11
)
{
	if (!Globals::cfg.ESP_Chams)
		return original_drawModel(model, edxDummy, a2, a3, a4, pos, a6, a7, a8, a9, a10, a11);

	auto plr = GetPlayerByPosition(pos);
	if (plr == nullptr)
		return original_drawModel(model, edxDummy, a2, a3, a4, pos, a6, a7, a8, a9, a10, a11);

	g_ChamsFlag = CheckPlayerEligibleForChams(plr);

	original_drawModel(model, edxDummy, a2, a3, a4, pos, a6, a7, a8, a9, a10, a11);
}

void PatchEntityCulling()
{
	void* patchAddr = reinterpret_cast<void*>(Globals::gameModuleBase + 0x63BDF);

	DWORD oldProtect{};
	VirtualProtect(patchAddr, 6, PAGE_EXECUTE_READWRITE, &oldProtect);

	memset(patchAddr, 0x90, 6); // -> NOP out the culling check
	FlushInstructionCache(GetCurrentProcess(), patchAddr, 6);

	VirtualProtect(patchAddr, 6, PAGE_EXECUTE_READ, nullptr);
}

bool Hooks::CreateChamsHooks() noexcept
{
	const auto md = GetModuleHandleA("opengl32.dll");
	LogSystem::Assert(md, "opengl32.dll not found!", true);

	auto glDrawRangeElementsEXT_fn = *reinterpret_cast<glDrawRangeElementsEXT_t*>(Globals::gameModuleBase + 0x17E138);
	const auto status1 = MH_CreateHook(
		glDrawRangeElementsEXT_fn, 
		glDrawRangeElementsEXT_hk, 
		reinterpret_cast<void**>(&original_glDrawRangeElementsEXT)
	);

	auto drawModel_fn = reinterpret_cast<drawModel_t>(Globals::gameModuleBase + 0x18440);
	const auto status2 = MH_CreateHook(
		drawModel_fn, 
		drawModel_hk, 
		reinterpret_cast<void**>(&original_drawModel)
	);

	PatchEntityCulling();

	return status1 == MH_OK && status2 == MH_OK;
}