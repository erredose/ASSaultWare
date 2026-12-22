#pragma once

#include "types.hpp"

namespace SDK
{
	namespace WindowUtils
	{
		namespace Internal
		{
			struct SDL_Window
			{
				char unk[24];
				Vector2Int screenSize;
			};

			SDL_Window* GetSDLWindow();

			void* GetGLContext();
		}

		inline void GetWindowSize(Vector2Int*& outSize)
		{
			outSize = &Internal::GetSDLWindow()->screenSize;
		}
	}
}