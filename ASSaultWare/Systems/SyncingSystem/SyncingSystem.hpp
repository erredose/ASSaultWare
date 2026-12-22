#pragma once

namespace SyncingSystem
{
	// -> Without this system data races with the own game are impossible to prevent.
	// -> To prevent data races, call SyncingSystem::ExecuteFunctionSynced() and put your code that touches game memory as the callback
	// -> Every argument must be passed as a pointer

	namespace Internal
	{
		void OnGameFrame() noexcept;
	}

	void ExecuteFunctionSynced(void(__fastcall* pfn)(void*, void*, void*, void*), void* pArg1, void* pArg2, void* pArg3, void* pArg4) noexcept;
}