#include "SyncingSystem.hpp"
#include "../LogSystem/LogSystem.hpp"
#include <vector>
#include <mutex>

struct Function
{
	void(__fastcall* pfn)(void*, void*, void*, void*);
	void* pArg1; void* pArg2; void* pArg3; void* pArg4;
};

std::vector<Function> fnStack{};
std::recursive_mutex fnStackMutex{};

void PopFn()
{
	LogSystem::Assert(fnStack.size() > 0, "Calling PopFn() too many times!", true);
	fnStack.pop_back();
}

bool PushFn(Function toPush)
{
	std::lock_guard<std::recursive_mutex> lock(fnStackMutex);
	for (const auto& fn : fnStack)
		if (toPush.pfn == fn.pfn)
			return false;

	fnStack.emplace_back(toPush);
	return true;
}

void SyncingSystem::Internal::OnGameFrame() noexcept
{
	std::lock_guard<std::recursive_mutex> lock(fnStackMutex);
	while (!fnStack.empty())
	{
		auto& fn = fnStack.back();
		fn.pfn(fn.pArg1, fn.pArg2, fn.pArg3, fn.pArg4);
		PopFn();
	}
}

void SyncingSystem::ExecuteFunctionSynced(void(__fastcall* pfn)(void*,void*,void*,void*), void* pArg1, void* pArg2, void* pArg3, void* pArg4) noexcept
{
	LogSystem::Assert(pfn != nullptr, "ExecuteFunctionSynced() pfn is a null pointer!", true);

	Function fn{};
	fn.pfn = pfn;
	fn.pArg1 = pArg1;
	fn.pArg2 = pArg2;
	fn.pArg3 = pArg3;
	fn.pArg4 = pArg4;
	PushFn(fn);
}
