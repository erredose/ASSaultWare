#pragma once

#include "Player.hpp"

namespace SDK
{
	class PlayerSystem
	{
	public:
		static PlayerSystem* Get();

		Player* GetLocalPlayer();

		Player** players;
	private:
		char unk[4];
	public:
		int playerCount;
	};
}