#include "Globals.hpp"
#include "Windows.h"
#include <thread>

#include "ExternalLibraries/ImGui/imgui.h"

void Globals::Init() noexcept
{
	Globals::gameModuleBase = reinterpret_cast<uintptr_t>(GetModuleHandleA("ac_client.exe"));

	Globals::cfg = ASSaultWareConfig();
}