#include "ThreadPool.hpp"

#include "Threads/Visuals.hpp"
#include "Threads/AimbotThread.hpp"

void ThreadPool::StartAll() noexcept
{
	VisualsThread::Start();
	AimbotThread::Start();
}