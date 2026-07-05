// HelloWorldDll.dll - Standalone DLL payload
#define _WIN32_WINNT 0x0601
#include <windows.h>
#include <wtsapi32.h>
#include <stdio.h>

#pragma comment(lib, "wtsapi32.lib")

void WriteLog(const char* logName, const char* format, ...) {
    char path[MAX_PATH];
    if (!GetTempPathA(sizeof(path), path)) return;
    strcat_s(path, sizeof(path), logName);

    SYSTEMTIME st;
    GetLocalTime(&st);

    char buffer[1024];
    int pre_len = sprintf_s(buffer, sizeof(buffer),
        "[%02d:%02d:%02d.%03d] [*] ",
        st.wHour, st.wMinute, st.wSecond, st.wMilliseconds);

    va_list args;
    va_start(args, format);
    vsnprintf_s(buffer + pre_len, sizeof(buffer) - pre_len, _TRUNCATE, format, args);
    va_end(args);

    HANDLE hFile = CreateFileA(path, FILE_APPEND_DATA, FILE_SHARE_READ,
        NULL, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
    if (hFile != INVALID_HANDLE_VALUE) {
        DWORD written;
        WriteFile(hFile, buffer, (DWORD)strlen(buffer), &written, NULL);
        WriteFile(hFile, "\r\n", 2, &written, NULL);
        CloseHandle(hFile);
    }
}

BOOL WINAPI DllMain(HINSTANCE hinstDLL, DWORD fdwReason, LPVOID lpvReserved) {
    if (fdwReason == DLL_PROCESS_ATTACH) {
        char dllPath[MAX_PATH];
        GetModuleFileNameA(hinstDLL, dllPath, sizeof(dllPath));

        char imagePath[MAX_PATH];
        GetModuleFileNameA(NULL, imagePath, sizeof(imagePath));

        WriteLog("HelloWorldDll.log",
            "DLL PROCESS ATTACH From '%s' [Pid: %lu, hModule: 0x%p, Image: '%s']",
            dllPath, GetCurrentProcessId(), hinstDLL, imagePath);
    }
    return TRUE;
}

__declspec(dllexport) void __stdcall HelloWorld(void) {
    DWORD sessionId = WTSGetActiveConsoleSessionId();
    if (sessionId != 0xFFFFFFFF) {
        DWORD response = 0;
        WTSSendMessageA(WTS_CURRENT_SERVER_HANDLE, sessionId,
            (LPSTR)"Hello World", 11,
            (LPSTR)"Hello from DLL", 16,
            MB_OK, 0, &response, FALSE);
    }
}