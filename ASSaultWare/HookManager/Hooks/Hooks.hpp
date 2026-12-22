#pragma once
#include <Windows.h>

namespace Hooks
{
	bool CreateRenderHooks() noexcept;
	bool CreateWindowProcedureHooks(HWND hwnd) noexcept;
	bool CreateSilentAimHooks() noexcept;
	bool CreateChamsHooks() noexcept;
}