#include <Windows.h>
#include "Hooks.hpp"
#include "../../Features/Rendering.hpp"
#include "../../Systems/LogSystem/LogSystem.hpp"

WNDPROC oWndProc = nullptr;

LRESULT WINAPI WndProc_hk(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
	if (Rendering::DoWindowProcedure(hWnd, msg, wParam, lParam))
		return true;

	return CallWindowProc(oWndProc, hWnd, msg, wParam, lParam);
}

bool Hooks::CreateWindowProcedureHooks(HWND hwnd) noexcept
{
	oWndProc = reinterpret_cast<WNDPROC>(SetWindowLongPtrA(hwnd, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(WndProc_hk)));
	return oWndProc != nullptr;
}