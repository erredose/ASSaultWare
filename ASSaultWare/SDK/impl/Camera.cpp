#include "Camera.hpp"
#include "../../Globals.hpp"

namespace SDK
{
        namespace Camera
        {
                bool WorldToScreen(const Vector3& pos, Vector2& outScreenPos)
                {
                        const auto* matrix = reinterpret_cast<matrix_4x4*>(Globals::gameModuleBase + 0x17DFD0);
                        Vector2Int* windowSize;
                        SDK::WindowUtils::GetWindowSize(windowSize);

                        return Internal::WorldToScreenInternal(pos, outScreenPos, matrix, windowSize);
                }
        }
}
