#include <Windows.h>

namespace Rendering
{
        void Init(HDC hdc) noexcept;
        void Render(HDC hdc) noexcept;
        bool DoWindowProcedure(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) noexcept;
}
