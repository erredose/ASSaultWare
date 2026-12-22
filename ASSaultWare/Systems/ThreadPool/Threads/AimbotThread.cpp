#include "AimbotThread.hpp"
#include <thread>
#include <Windows.h>
#include "../../../Features/Aimbot.hpp"

void AimbotLoop()
{
	while (true)
	{
		Aimbot::Tick();
		Sleep(1);
	}
}

void AimbotThread::Start() noexcept
{
	std::thread t(AimbotLoop);
	t.detach();
}