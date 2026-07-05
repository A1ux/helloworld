// HelloWorldSrvc.exe - Standalone service executable
#define _WIN32_WINNT 0x0601
#include <windows.h>
#include <wtsapi32.h>
#include <stdio.h>

#pragma comment(lib, "wtsapi32.lib")

SERVICE_STATUS        gSvcStatus = { 0 };
SERVICE_STATUS_HANDLE gSvcStatusHandle = NULL;
HANDLE                gSvcStopEvent = NULL;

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

VOID WINAPI SvcCtrlHandler(DWORD dwCtrl) {
    if (dwCtrl == SERVICE_CONTROL_STOP) {
        gSvcStatus.dwCurrentState = SERVICE_STOP_PENDING;
        SetServiceStatus(gSvcStatusHandle, &gSvcStatus);
        SetEvent(gSvcStopEvent);
    }
}

VOID WINAPI ServiceMain(DWORD argc, LPSTR* argv) {
    gSvcStatusHandle = RegisterServiceCtrlHandlerA("HelloWorldSrvc", SvcCtrlHandler);
    if (!gSvcStatusHandle) return;

    gSvcStatus.dwServiceType = SERVICE_WIN32_OWN_PROCESS;
    gSvcStatus.dwCurrentState = SERVICE_START_PENDING;
    gSvcStatus.dwControlsAccepted = 0;
    SetServiceStatus(gSvcStatusHandle, &gSvcStatus);

    gSvcStopEvent = CreateEvent(NULL, TRUE, FALSE, NULL);

    gSvcStatus.dwCurrentState = SERVICE_RUNNING;
    gSvcStatus.dwControlsAccepted = SERVICE_ACCEPT_STOP;
    SetServiceStatus(gSvcStatusHandle, &gSvcStatus);

    // Log and payload
    char svcPath[MAX_PATH];
    GetModuleFileNameA(NULL, svcPath, sizeof(svcPath));
    WriteLog("HelloWorldSrvc.log", "SERVICE START From '%s' [Pid: %lu]",
        svcPath, GetCurrentProcessId());

    DWORD sessionId = WTSGetActiveConsoleSessionId();
    if (sessionId != 0xFFFFFFFF) {
        DWORD response = 0;
        WTSSendMessageA(WTS_CURRENT_SERVER_HANDLE, sessionId,
            (LPSTR)"Hello World", 11,
            (LPSTR)"Hello from service", 19,
            MB_OK, 0, &response, FALSE);
    }

    // Stop the service immediately after executing payload
    gSvcStatus.dwCurrentState = SERVICE_STOPPED;
    SetServiceStatus(gSvcStatusHandle, &gSvcStatus);
}

int main(void) {
    SERVICE_TABLE_ENTRYA dispatchTable[] = {
        { (LPSTR)"HelloWorldSrvc", ServiceMain },
        { NULL, NULL }
    };

    if (!StartServiceCtrlDispatcherA(dispatchTable)) {
        // Running as a normal executable (not started by SCM)
        char exePath[MAX_PATH];
        GetModuleFileNameA(NULL, exePath, sizeof(exePath));
        WriteLog("HelloWorldSrvc.log", "EXECUTION (not service) From '%s' [Pid: %lu]",
            exePath, GetCurrentProcessId());

        DWORD sessionId = WTSGetActiveConsoleSessionId();
        if (sessionId != 0xFFFFFFFF) {
            DWORD response = 0;
            WTSSendMessageA(WTS_CURRENT_SERVER_HANDLE, sessionId,
                (LPSTR)"Hello World", 11,
                (LPSTR)"Hello from service EXE", 22,
                MB_OK, 0, &response, FALSE);
        }
    }
    return 0;
}