#pragma once

enum EBoxType
{
	Normal,
	Filled,
	Corner
};

enum EHealthDisplayType
{
	Bar,
	Number
};

enum EAimbotType
{
	Aimlock,
	Silent_Aim
};

struct ASSaultWareConfig
{
	bool ESP;
	bool ESP_Name;
	bool ESP_Distance;
	bool ESP_Box;
	bool ESP_Health;
	bool ESP_Chams;
	bool ESP_Skeleton;
	bool Aimbot;
	EAimbotType Aimbot_Type;
	EBoxType ESP_BoxType;
	EHealthDisplayType ESP_HealthType;
};

namespace Globals
{
	inline bool isMenuOpen = true;
	inline unsigned long gameModuleBase;
	inline ASSaultWareConfig cfg;

	void Init() noexcept;
}