#include "PlayerSystem.hpp"
#include "../../Globals.hpp"

using namespace SDK;

PlayerSystem* PlayerSystem::Get()
{
	return reinterpret_cast<PlayerSystem*>(Globals::gameModuleBase + 0x191FCC);
	//return reinterpret_cast<PlayerSystem*>(Globals::gameModuleBase + 0x18AC04);
}

Player* PlayerSystem::GetLocalPlayer()
{
	return *reinterpret_cast<Player**>(Globals::gameModuleBase + 0x17E0A8);
}