#include <windows.h>
#include <stdio.h>
#include <tchar.h>

int main() {
    STARTUPINFO si;
    PROCESS_INFORMATION pi;

    ZeroMemory(&si, sizeof(si));
    si.cb = sizeof(si);
    ZeroMemory(&pi, sizeof(pi));

    TCHAR notepadPath[MAX_PATH];
    GetSystemDirectory(notepadPath, MAX_PATH);
    _tcscat_s(notepadPath, MAX_PATH, _T("\\notepad.exe"));

    if (!CreateProcess(
        NULL,
        notepadPath,
        NULL,
        NULL,
        FALSE,
        0,
        NULL,
        NULL,
        &si,
        &pi
    )) {
        printf("CreateProcess failed (%d).\n", GetLastError());
        return 1;
    }


    // Ждать до тех пор, пока дочерний процесс не выйдет из работы.
    DWORD waitRes = WaitForSingleObject(pi.hProcess, INFINITE);
    if (waitRes == WAIT_FAILED) {
        printf("WaitForSingleObject failed (%d).\n", GetLastError());
    }


    // Закроем дескрипторы процесса и потока.
    if (!CloseHandle(pi.hProcess)) {
        printf("CloseHandle for process failed (%d).\n", GetLastError());
    }
    if (!CloseHandle(pi.hThread)) {
        printf("CloseHandle for thread failed (%d).\n", GetLastError());
    }

    return 0;
}