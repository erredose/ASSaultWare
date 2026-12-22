#include "ESP.hpp"
#include "../Globals.hpp"

#include "../ExternalLibraries/ImGui/imgui.h"
#include "../Systems/LogSystem/LogSystem.hpp"
#include "../SDK/SDK.hpp"


#include <vector>
#include <format>
#include <algorithm>
#include <cmath>

using namespace SDK;

namespace ImGuiHelper
{
	union Color
	{
		int int32;
		struct
		{
			uint8_t r;
			uint8_t g;
			uint8_t b;
			uint8_t a;
		};

		constexpr Color(uint8_t r, uint8_t g, uint8_t b, uint8_t a) : r(r), g(g), b(b), a(a) {}

		constexpr static Color Lerp(int value, Color fromColor, int fromValue, Color toColor, int toValue)
		{
			const float t = static_cast<float>(value - fromValue) /
				static_cast<float>(toValue - fromValue);

			return Color(
				static_cast<uint8_t>(fromColor.r + (toColor.r - fromColor.r) * t),
				static_cast<uint8_t>(fromColor.g + (toColor.g - fromColor.g) * t),
				static_cast<uint8_t>(fromColor.b + (toColor.b - fromColor.b) * t),
				static_cast<uint8_t>(fromColor.a + (toColor.a - fromColor.a) * t)
			);
		}

		constexpr operator ImU32() const { return int32; }
	};

	ImDrawList* GetTarget()
	{
		return ImGui::GetBackgroundDrawList();
	}

	void DrawLine(const Vector2& from, const Vector2& to, Color color, float thickness = 1.0f)
	{
		GetTarget()->AddLine(reinterpret_cast<const ImVec2&>(from), reinterpret_cast<const ImVec2&>(to), color, thickness);
	}

	void DrawCircle(const Vector2& position, Color color, float radius, float thickness = 1.0f, int segments = 64)
	{
		GetTarget()->AddCircle(reinterpret_cast<const ImVec2&>(position), radius, color, segments, thickness);
	}

	void DrawCircleFilled(const Vector2& position, Color color, float radius, int segments = 64)
	{
		GetTarget()->AddCircleFilled(reinterpret_cast<const ImVec2&>(position), radius, color, segments);
	}

	void DrawRect(const Vector2& min, const Vector2& max, Color color, float thickness = 1.0f, float rounding = 0.0f)
	{
		GetTarget()->AddRect(reinterpret_cast<const ImVec2&>(min), reinterpret_cast<const ImVec2&>(max), color, rounding, 0, thickness);
	}

	void DrawRectFilled(const Vector2& min, const Vector2& max, Color color, float rounding = 0.0f)
	{
		GetTarget()->AddRectFilled(reinterpret_cast<const ImVec2&>(min), reinterpret_cast<const ImVec2&>(max), color, rounding);
	}

	void DrawRectGradient(const Vector2& min, const Vector2& max, Color from, Color to, bool vertical = true)
	{
		if (vertical)
			GetTarget()->AddRectFilledMultiColor(reinterpret_cast<const ImVec2&>(min), reinterpret_cast<const ImVec2&>(max), from, from, to, to);
		else
			GetTarget()->AddRectFilledMultiColor(reinterpret_cast<const ImVec2&>(min), reinterpret_cast<const ImVec2&>(max), from, to, to, from);
	}

	// Rect described by its centre instead of its corners.
	void DrawBox(const Vector2& center, const Vector2& size, Color color, float thickness = 1.0f, float rounding = 0.0f)
	{
		const Vector2 half(size.x * 0.5f, size.y * 0.5f);
		DrawRect(Vector2(center.x - half.x, center.y - half.y),
			Vector2(center.x + half.x, center.y + half.y), color, thickness, rounding);
	}

	void DrawBoxFilled(const Vector2& center, const Vector2& size, Color color, float rounding = 0.0f)
	{
		const Vector2 half(size.x * 0.5f, size.y * 0.5f);
		DrawRectFilled(Vector2(center.x - half.x, center.y - half.y),
			Vector2(center.x + half.x, center.y + half.y), color, rounding);
	}

	// Only the four corners of the rect, each leg is lengthRatio of the side.
	void DrawCornerRect(const Vector2& min, const Vector2& max, Color color, float thickness = 1.0f, float lengthRatio = 0.25f)
	{
		const float w = max.x - min.x;
		const float h = max.y - min.y;
		const float lx = w * std::clamp(lengthRatio, 0.0f, 0.5f);
		const float ly = h * std::clamp(lengthRatio, 0.0f, 0.5f);

		ImDrawList* dl = GetTarget();
		// top left
		dl->AddLine(reinterpret_cast<const ImVec2&>(min), ImVec2(min.x + lx, min.y), color, thickness);
		dl->AddLine(reinterpret_cast<const ImVec2&>(min), ImVec2(min.x, min.y + ly), color, thickness);
		// top right
		dl->AddLine(ImVec2(max.x, min.y), ImVec2(max.x - lx, min.y), color, thickness);
		dl->AddLine(ImVec2(max.x, min.y), ImVec2(max.x, min.y + ly), color, thickness);
		// bottom left
		dl->AddLine(ImVec2(min.x, max.y), ImVec2(min.x + lx, max.y), color, thickness);
		dl->AddLine(ImVec2(min.x, max.y), ImVec2(min.x, max.y - ly), color, thickness);
		// bottom right
		dl->AddLine(reinterpret_cast<const ImVec2&>(max), ImVec2(max.x - lx, max.y), color, thickness);
		dl->AddLine(reinterpret_cast<const ImVec2&>(max), ImVec2(max.x, max.y - ly), color, thickness);
	}

	void DrawText_(const Vector2& position, Color color, const char* text)
	{
		auto* dl = GetTarget();

		ImVec2 textSize = ImGui::CalcTextSize(text);

		ImVec2 centeredPos(
			position.x - textSize.x * 0.5f,
			position.y - textSize.y * 0.5f
		);

		dl->AddText(centeredPos, color.int32, text);
	}
}

PlayerSystem* g_PlayerSystem = nullptr;
Player* g_LocalPlr = nullptr;

union PackedVector2
{
	Vector4 v4;
	struct
	{
		Vector2 first;
		Vector2 second;
	};

	constexpr void Unpack(Vector2& outFirst, Vector2& outSecond)
	{
		outFirst = this->first;
		outSecond = this->second;
	}

	PackedVector2(const Vector2& v1, const Vector2& v2) : v4({ v1.x, v1.y, v2.x, v2.y }) {}
};

PackedVector2 CalculatePlayerBoxDimensions(Vector2 plrBottom, Vector2 plrTop)
{
	float height = plrBottom.y - plrTop.y;
	float width = height * 0.5f;

	Vector2 boxMin{
		plrTop.x - width * 0.6f,
		plrTop.y
	};

	Vector2 boxMax{
		plrTop.x + width * 0.6f,
		plrBottom.y
	};

	return { boxMin, boxMax };
}

void DrawPlayerBox(Vector2 boxMin, Vector2 boxMax)
{
	using namespace SDK;
	using namespace ImGuiHelper;

	switch (Globals::cfg.ESP_BoxType)
	{
	case Normal:
		DrawRect(boxMin, boxMax, { 255,255,255,255 });
		break;
	case Filled:
		DrawRect(boxMin, boxMax, { 255,255,255,255 });
		DrawRectFilled(boxMin, boxMax, { 255,255,255,70 });
		break;
	case Corner:
		DrawCornerRect(boxMin, boxMax, { 255,255,255,255 });
		break;
	}
}

void DrawPlayerDistance(SDK::Vector3* plrPos, const Vector2& textPos)
{
	int dist = plrPos->distance(*g_LocalPlr->GetPosition());
	ImGuiHelper::DrawText_(textPos, { 255,255,255,255 }, std::format("[{}M]", dist).c_str());
}

void DrawPlayerName(const char* name, const Vector2& textPos)
{
	ImGuiHelper::DrawText_(textPos, { 255,255,255,255 }, name);
}

constexpr ImGuiHelper::Color GetHealthColor(int health)
{
	return ImGuiHelper::Color::Lerp(health, { 0,255,0,255 }, 100, { 255,0,0,255 }, 0);
}

void DrawHealthBar(int health, Vector2 top, float bottomY)
{
	
	float height = bottomY - top.y;
	float healthY = bottomY - (height * (health / 100.0f));

	ImGuiHelper::DrawLine(
		{ top.x, healthY },
		{ top.x, bottomY },
		GetHealthColor(health),
		3.f
	);
}

void DrawHealthNumber(int health, Vector2 pos)
{
	ImGuiHelper::DrawText_(pos, GetHealthColor(health), std::format("{}", health).c_str());
}

void DrawHealth(int health, const Vector2& boxMin, const Vector2& boxMax)
{

	if (Globals::cfg.ESP_HealthType == Bar)
	{
		Vector2 topHealthPos = { boxMin.x - 7.f, boxMin.y };
		DrawHealthBar(health, topHealthPos, boxMax.y);
	}
	else
	{
		Vector2 topHealthPos = { boxMin.x - 12.f, boxMin.y + 4.f};
		DrawHealthNumber(health, topHealthPos);
	}
}

void DrawPlayer(Player* plr)
{
	using namespace SDK;
	using namespace ImGuiHelper;

	Vector3 playerPos = { *plr->GetPosition() };
	Vector2 bottom{};
	if (!Camera::WorldToScreen(playerPos, bottom))
		return;

	playerPos.z += 5.25f;
	Vector2 top{};
	if (!Camera::WorldToScreen(playerPos, top))
		return;

	Vector2 boxMin;
	Vector2 boxMax;
	CalculatePlayerBoxDimensions(bottom, top).Unpack(boxMin, boxMax);

	using namespace Globals;
	if (cfg.ESP_Box)
		DrawPlayerBox(boxMin, boxMax);

	if (cfg.ESP_Distance)
		DrawPlayerDistance(plr->GetPosition(), Vector2(top.x, boxMax.y + 7.f));

	if (cfg.ESP_Name)
		DrawPlayerName(plr->GetName(), Vector2(top.x, boxMin.y - 7.f));

	if (cfg.ESP_Health)
		DrawHealth(plr->GetHealth(), boxMin, boxMax);
}

void ESP::Draw() noexcept
{
	if (g_PlayerSystem == nullptr)
		return;

	int hp = g_LocalPlr->GetHealth();
	if (hp <= 0 || hp > 100)
		return;

	int i = g_PlayerSystem->playerCount - 1;
	for (; i >= 0; --i)
	{
		Player* currentPlr = g_PlayerSystem->players[i];

		int health = currentPlr->GetHealth();
		if (health <= 0 || health > 100)
			continue;

		if (MatchConfig::Get()->IsMatchTeamBased() && currentPlr->GetTeam() == g_LocalPlr->GetTeam())
			continue;

		DrawPlayer(currentPlr);
	}
}

void ESP::Tick() noexcept
{
	g_PlayerSystem = PlayerSystem::Get();
	g_LocalPlr = g_PlayerSystem->GetLocalPlayer();
}