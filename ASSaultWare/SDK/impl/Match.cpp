#include "Match.hpp"
#include "../../Globals.hpp"

namespace SDK
{
        MatchConfig* MatchConfig::Get()
        {
                return reinterpret_cast<MatchConfig*>(Globals::gameModuleBase + 0x18ABF8);
        }
}
