#include <iostream>
#include <filesystem>
#include <Windows.h>
#include <TlHelp32.h>

void InjectDll(HANDLE hProc, std::wstring dllPath)
{
	std::wcout << "Dll path: " << dllPath << "\n";

	void* alloc = VirtualAllocEx(hProc, nullptr, MAX_PATH * sizeof(wchar_t), MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);
	if (!alloc)
	{
		std::cerr << "Failed to allocate memory.\n";
		std::cin.get();
		return;
	}

	if (!WriteProcessMemory(hProc, alloc, dllPath.c_str(), dllPath.size() * sizeof(wchar_t), nullptr))
	{
		std::cerr << "Failed to WPM.\n";
		std::cin.get();
		return;
	}

	if (!CreateRemoteThread(hProc, nullptr, 0, (LPTHREAD_START_ROUTINE)LoadLibraryW, alloc, 0, nullptr))
	{
		std::cerr << "Failed to create thread.\n";
		std::cin.get();
		return;
	}
}

DWORD GetPID(const std::wstring& processName)
{
	HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
	if (snapshot == INVALID_HANDLE_VALUE)
		return 0;

	PROCESSENTRY32W pe{};
	pe.dwSize = sizeof(pe);

	if (Process32FirstW(snapshot, &pe))
	{
		do
		{
			if (_wcsicmp(pe.szExeFile, processName.c_str()) == 0)
			{
				CloseHandle(snapshot);
				return pe.th32ProcessID;
			}
		} while (Process32NextW(snapshot, &pe));
	}

	CloseHandle(snapshot);
	return 0; // Not found
}

std::filesystem::path GetExeDirectory()
{
	wchar_t buffer[MAX_PATH];

	DWORD length = GetModuleFileNameW(
		nullptr,       // current executable
		buffer,
		MAX_PATH
	);

	return std::filesystem::path(buffer, buffer + length).parent_path();
}

int main()
{
	const std::wstring targetProcess = L"ac_client.exe";
	const std::wstring dllName = L"ASSaultWare.dll";

	auto dllPath = GetExeDirectory() / dllName;

	const auto pid = GetPID(targetProcess);
	if (!pid)
	{
		std::cerr << "Failed to find target process.\n";
		std::cin.get();
		return -1;
	}

	InjectDll(OpenProcess(PROCESS_ALL_ACCESS, FALSE, pid), dllPath.wstring());
}
