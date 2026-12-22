#include "MouseLock.hpp"

#include "../../Systems/LogSystem/LogSystem.hpp"
#include <Windows.h>

void SDK::MouseLock::SetCursorState(bool isActive)
{
	if (!Internal::SDL_ShowCursor)
	{
		const auto sdl2Module = GetModuleHandleA("SDL2.dll");
		if (!sdl2Module)
			return;

		const auto fn1 = GetProcAddress(sdl2Module, "SDL_ShowCursor");
		if (!fn1)
			return;
		Internal::SDL_ShowCursor = reinterpret_cast<Internal::SDL_ShowCursor_t>(fn1);
		LogSystem::Info("SDL_ShowCursor: %p", Internal::SDL_ShowCursor);

		const auto fn2 = GetProcAddress(sdl2Module, "SDL_SetRelativeMouseMode");
		if (!fn2)
			return;
		Internal::SDL_SetRelativeMouseMode = reinterpret_cast<Internal::SDL_SetRelativeMouseMode_t>(fn2);
		LogSystem::Info("SDL_SetRelativeMouseMode: %p", Internal::SDL_SetRelativeMouseMode);
	}

	Internal::SDL_ShowCursor(isActive ? Internal::SDL_ENABLE : Internal::SDL_DISABLE);
	Internal::SDL_SetRelativeMouseMode(isActive ? Internal::SDL_DISABLE : Internal::SDL_ENABLE);
}