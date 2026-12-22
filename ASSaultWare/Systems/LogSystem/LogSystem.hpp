#pragma once

#include <cstdio>
#include <cstdarg>
#include <Windows.h>

namespace LogSystem
{
	namespace Internal
	{
		extern FILE* g_LogFile;
		extern HANDLE g_ConsoleHandle;
		extern bool g_IsInitialized;
	}

	/// <summary>
	/// Initializes the logging system by allocating a console from the DLL.
	/// </summary>
	inline void Initialize() noexcept
	{
#ifdef _DEBUG
		if (Internal::g_IsInitialized)
			return;

		// Allocate a console window for the DLL
		if (AllocConsole())
		{
			// Redirect stdout to the console
			freopen_s(&Internal::g_LogFile, "CONOUT$", "w", stdout);
			Internal::g_ConsoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
		}

		Internal::g_IsInitialized = true;
#endif
	}

	/// <summary>
	/// Logs a formatted debug message to the console.
	/// </summary>
	/// <param name="msg">Format string (printf-style)</param>
	/// <param name="">Variable arguments matching the format string</param>
	inline void DebugLog(const char* msg, ...) noexcept
	{
#ifdef _DEBUG
		if (!Internal::g_IsInitialized || !msg)
			return;

		va_list args;
		va_start(args, msg);
		vfprintf_s(stdout, msg, args);
		va_end(args);

		fflush(stdout);
#endif
	}

	/// <summary>
	/// Logs a message with a newline.
	/// </summary>
	inline void DebugLogLine(const char* msg, ...) noexcept
	{
#ifdef _DEBUG
		if (!Internal::g_IsInitialized || !msg)
			return;

		va_list args;
		va_start(args, msg);
		vfprintf_s(stdout, msg, args);
		va_end(args);

		fprintf_s(stdout, "\n");
		fflush(stdout);
#endif
	}

	/// <summary>
	/// Logs an error message to the console.
	/// </summary>
	inline void Error(const char* msg, ...) noexcept
	{
#ifdef _DEBUG
		if (!Internal::g_IsInitialized || !msg)
			return;

		va_list args;
		va_start(args, msg);
		fprintf_s(stdout, "[ERROR] ");
		vfprintf_s(stdout, msg, args);
		fprintf_s(stdout, "\n");
		va_end(args);

		fflush(stdout);
#endif
	}

	/// <summary>
	/// Logs a warning message to the console.
	/// </summary>
	inline void Warning(const char* msg, ...) noexcept
	{
#ifdef _DEBUG
		if (!Internal::g_IsInitialized || !msg)
			return;

		va_list args;
		va_start(args, msg);
		fprintf_s(stdout, "[WARNING] ");
		vfprintf_s(stdout, msg, args);
		fprintf_s(stdout, "\n");
		va_end(args);

		fflush(stdout);
#endif
	}

	/// <summary>
	/// Logs an info message to the console.
	/// </summary>
	inline void Info(const char* msg, ...) noexcept
	{
#ifdef _DEBUG
		if (!Internal::g_IsInitialized || !msg)
			return;

		va_list args;
		va_start(args, msg);
		fprintf_s(stdout, "[INFO] ");
		vfprintf_s(stdout, msg, args);
		fprintf_s(stdout, "\n");
		va_end(args);

		fflush(stdout);
#endif
	}

	/// <summary>
	/// Asserts that a condition is true. 
	/// Logs an error if the condition is false and if shouldDebugBreak is true it also does a breakpoint.
	/// </summary>
	/// <param name="condition">The condition to assert</param>
	/// <param name="msg">Optional error message (printf-style)</param>
	inline void Assert(bool condition, const char* msg = nullptr, bool shouldDebugBreak = false, ...) noexcept
	{
#ifdef _DEBUG
		if (condition)
			return;

		if (Internal::g_IsInitialized)
		{
			if (msg)
			{
				va_list args;
				va_start(args, msg);
				fprintf_s(stdout, "[ERROR] Assertion failed: ");
				vfprintf_s(stdout, msg, args);
				va_end(args);
				fprintf_s(stdout, "\n");
			}
			else
			{
				Error("Assertion failed: No message provided");
			}
			fflush(stdout);
		}

		if (shouldDebugBreak)
		{
			MessageBoxA(nullptr, "Check console for more details.", "Assertion Failed!", MB_OK | MB_ICONERROR);
			__debugbreak();
		}
#endif		
	}
}