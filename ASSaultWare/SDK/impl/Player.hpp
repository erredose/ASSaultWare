#pragma once

#include "types.hpp"

namespace SDK
{
	class Player
	{
	public:
		inline void** GetVTable()
		{
			return *reinterpret_cast<void***>(&this->fields[0x0]);
		}

		inline Vector3* GetEyePosition()
		{
			return reinterpret_cast<Vector3*>(&this->fields[0x4]);
		}

		inline Vector3* GetPosition()
		{
			return reinterpret_cast<Vector3*>(&this->fields[0x28]);
		}

		inline Vector3* GetViewAngles()
		{
			return reinterpret_cast<Vector3*>(&this->fields[0x34]);
		}

		inline int GetHealth()
		{
			return *reinterpret_cast<int*>(&this->fields[0xEC]);
		}

		inline bool GetIsShooting()
		{
			return *reinterpret_cast<bool*>(&this->fields[0x204]);
		}

		inline char* GetName()
		{
			return reinterpret_cast<char*>(&this->fields[0x205]);
		}

		inline int GetTeam()
		{
			return *reinterpret_cast<int*>(&this->fields[0x30C]);
		}
		
	private:
		char fields[0x418];
	};
}