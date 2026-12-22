#pragma once

namespace SDK
{
	namespace MouseLock
	{
		namespace Internal
		{
			inline constexpr int SDL_ENABLE = 1;
			inline constexpr int SDL_DISABLE = 0;

			using SDL_ShowCursor_t = int(__cdecl*)(int value);
			inline SDL_ShowCursor_t SDL_ShowCursor = nullptr;

			using SDL_SetRelativeMouseMode_t = int(__cdecl*)(int value);
			inline SDL_SetRelativeMouseMode_t SDL_SetRelativeMouseMode = nullptr;
		}

		void SetCursorState(bool isActive);
	}
}