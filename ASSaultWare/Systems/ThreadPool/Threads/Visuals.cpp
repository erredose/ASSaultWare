#include "Visuals.hpp"
#include <windows.h>
#include <thread>

#include "../../../Globals.hpp"
#include "../../../Features/ESP.hpp"

bool GetMenuState()
{
	static bool lastPressed = false;
	bool shouldOpen = false;

	if (GetAsyncKeyState(VK_INSERT) & 0x8000)
	{
		if (!lastPressed)
			shouldOpen = true;

		lastPressed = true;
	}
	else
		lastPressed = false;

	return shouldOpen;
}

void VisualsLoop()
{
	while (true)
	{
		if (GetMenuState())
			Globals::isMenuOpen = !Globals::isMenuOpen;

		ESP::Tick();
		Sleep(5);
	}
}

void VisualsThread::Start() noexcept
{
	std::thread t(VisualsLoop);
	t.detach();
}