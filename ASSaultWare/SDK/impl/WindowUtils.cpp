#include "WindowUtils.hpp"
#include "../../Globals.hpp"

namespace SDK
{
        namespace WindowUtils
        {
                namespace Internal
                {
                        SDL_Window* GetSDLWindow()
                        {
                                return *reinterpret_cast<SDL_Window**>(Globals::gameModuleBase + 0x185870);
                        }

                        void* GetGLContext()
                        {
                                return *reinterpret_cast<void**>(Globals::gameModuleBase + 0x185880);
                        }
                }
        }
}
