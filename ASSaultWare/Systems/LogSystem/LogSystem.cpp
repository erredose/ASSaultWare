#include "LogSystem.hpp"

namespace LogSystem::Internal
{
	FILE* g_LogFile = nullptr;
	HANDLE g_ConsoleHandle = nullptr;
	bool g_IsInitialized = false;
}