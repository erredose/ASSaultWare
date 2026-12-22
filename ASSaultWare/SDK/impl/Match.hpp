#pragma once

#include "PlayerSystem.hpp"

namespace SDK
{
	class MatchConfig
	{
	public:
		inline bool IsMatchTeamBased()
		{
			auto matchType = this->GetMatchType();

			bool isMatchTeamBased = (
				matchType == 4 ||
				matchType == 5 ||
				matchType == 7 ||
				matchType == 11 ||
				matchType == 13 ||
				matchType == 14 ||
				matchType == 16 ||
				matchType == 17 ||
				matchType == 20 ||
				matchType == 21
			);
			return isMatchTeamBased;
		}

		inline int GetMatchType()
		{
			return *reinterpret_cast<int*>(&this->fields[0]);
		}

		static MatchConfig* Get();

	private:
		unsigned char fields[64];
	};
}
