#include "Menu.hpp"

#include "../ExternalLibraries/imgui/imgui.h"
#include "../Globals.hpp"

extern ImFont* g_bigFont;
extern ImFont* g_midFont;
extern ImFont* g_stdFont;

enum ETabs
{
	ESP = 0,
	Aimbot,
	Exploits,
	Colors,
	About
};

void MoveNextItem(float indentationInPixels_x, float indentationInPixels_y)
{
	auto cursorPos = ImGui::GetCursorPos();
	cursorPos.x += indentationInPixels_x;
	cursorPos.y += indentationInPixels_y;
	ImGui::SetCursorPos(cursorPos);
}

constexpr float childItemIndentation = 30.f;
constexpr float tabTitleContentSeparation = 20.f;
constexpr float secondColumnIndentation = childItemIndentation * 10.f;

void DrawESPTab()
{
	ImGui::PushFont(g_midFont);
	ImGui::Text("ESP Configuration:");
	ImGui::PopFont();

	auto& cfg = Globals::cfg;

	MoveNextItem(childItemIndentation, tabTitleContentSeparation);
	ImGui::Checkbox("Enabled", &cfg.ESP);

	if (!Globals::cfg.ESP)
		return;

	float topY = ImGui::GetCursorPosY();

	MoveNextItem(childItemIndentation * 2, 0);
	ImGui::Checkbox("Box", &cfg.ESP_Box);

	if (cfg.ESP_Box)
	{
		MoveNextItem(childItemIndentation * 3, 0);
		int currentBoxType = static_cast<int>(cfg.ESP_BoxType);

		ImGui::SetNextItemWidth(80);
		if (ImGui::Combo("Box Type", &currentBoxType, "Normal\0Filled\0Corner"))
			cfg.ESP_BoxType = static_cast<EBoxType>(currentBoxType);
	}

	MoveNextItem(childItemIndentation * 2, 0);
	ImGui::Checkbox("Distance", &cfg.ESP_Distance);
	MoveNextItem(childItemIndentation * 2, 0);
	ImGui::Checkbox("Name", &cfg.ESP_Name);
	MoveNextItem(childItemIndentation * 2, 0);
	ImGui::Checkbox("Health", &cfg.ESP_Health);
	if (cfg.ESP_Health)
	{
		MoveNextItem(childItemIndentation * 3, 0);
		int currentHealthType = static_cast<int>(cfg.ESP_HealthType);

		ImGui::SetNextItemWidth(80);
		if (ImGui::Combo("Health Type", &currentHealthType, "Bar\0Number"))
			cfg.ESP_HealthType = static_cast<EHealthDisplayType>(currentHealthType);
	}

	// Second column
	MoveNextItem(secondColumnIndentation, 0);
	ImGui::SetCursorPosY(topY);
	ImGui::Checkbox("Chams", &cfg.ESP_Chams);

	MoveNextItem(secondColumnIndentation, 0);
	ImGui::Checkbox("Skeleton", &cfg.ESP_Skeleton);
}

void DrawAimbotTab()
{
	ImGui::PushFont(g_midFont);
	ImGui::Text("Aimbot Configuration:");
	ImGui::PopFont();

	auto& cfg = Globals::cfg;

	MoveNextItem(childItemIndentation, tabTitleContentSeparation);
	ImGui::Checkbox("Enabled", &cfg.Aimbot);

	if (!cfg.Aimbot)
		return;

	MoveNextItem(childItemIndentation * 2, 0);
	int currentAimbotType = static_cast<int>(cfg.Aimbot_Type);

	ImGui::SetNextItemWidth(80);
	if (ImGui::Combo("Aimbot Type", &currentAimbotType, "Aimlock\0Silent Aim"))
		cfg.Aimbot_Type = static_cast<EAimbotType>(currentAimbotType);
}

void Menu::Draw() noexcept
{
	ImGui::SetNextWindowSize({ 700, 500 });

	ImGui::PushFont(g_bigFont);
	ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 5.0f);
	ImGui::Begin("ASSaultWare", nullptr, ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize);
	ImGui::PopStyleVar();
	ImGui::PopFont();

	ImGui::PushFont(g_stdFont);
	ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(4, 2));

	static ETabs currentTab = ESP;

	ImGui::BeginChild("Sidebar", ImVec2(150, 0));
	constexpr float buttonSpacing = 5.f;
	ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(0, buttonSpacing));
	ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
	ImGui::PushFont(g_midFont);

	ImVec2 buttonSize = {
		ImGui::GetContentRegionAvail().x,
		(ImGui::GetContentRegionAvail().y - buttonSpacing * 4) / 5.0f
	};

	if (ImGui::Button("ESP", buttonSize))
		currentTab = ESP;

	if (ImGui::Button("Aimbot", buttonSize))
		currentTab = Aimbot;

	if (ImGui::Button("Exploits", buttonSize))
		currentTab = Exploits;

	if (ImGui::Button("Colors", buttonSize))
		currentTab = Colors;

	if (ImGui::Button("About", buttonSize))
		currentTab = About;

	ImGui::PopFont();
	ImGui::PopStyleVar(2);
	ImGui::EndChild();

	ImGui::SameLine();
	ImGui::BeginChild("Content", { 0, 0 });

	MoveNextItem(childItemIndentation, 25);
	switch (currentTab)
	{
	case ESP:
		DrawESPTab();
		break;
	case Aimbot:
		DrawAimbotTab();
		break;
	case Exploits:
		ImGui::Text("WIP");
		break;
	case Colors:
		ImGui::Text("WIP");
		break;
	case About:
		ImGui::Text("WIP");
		break;
	}

	ImGui::EndChild();

	ImGui::PopFont();
	ImGui::PopStyleVar();

	ImGui::End();
}
