#include <windows.h>
#include <stdio.h>

volatile long Var = 0;
const int THREAD_COUNT = 20;
const int ITERATIONS = 100000000;

DWORD WINAPI IncrementThread(LPVOID lpParam) {
    volatile long* pVar = (volatile long*)lpParam;
    for (int i = 0; i < ITERATIONS; i++) {
        (*pVar)++;
    }
    ExitThread(0);
    return 0;
}

DWORD WINAPI DecrementThread(LPVOID lpParam) {
    volatile long* pVar = (volatile long*)lpParam;
    for (int i = 0; i < ITERATIONS; i++) {
        (*pVar)--;
    }
    ExitThread(0);
    return 0;
}

int main() {
    HANDLE threads[THREAD_COUNT];
    DWORD threadId;

    printf("Initial Var value: %d\n", Var);

    for (int i = 0; i < THREAD_COUNT; i++) {
        if (i < 10) {
            threads[i] = CreateThread(
                NULL,
                0,
                IncrementThread,
                (LPVOID)&Var,
                0,
                &threadId
            );
        }
        else {
            threads[i] = CreateThread(
                NULL,
                0,
                DecrementThread,
                (LPVOID)&Var,
                0,
                &threadId
            );
        }

        if (threads[i] == NULL) {
            printf("CreateThread failed for thread %d (%d)\n", i, GetLastError());
            for (int j = 0; j < i; j++) {
                CloseHandle(threads[j]);
            }
            return 1;
        }
    }

    DWORD waitResult = WaitForMultipleObjects(THREAD_COUNT, threads, TRUE, INFINITE);
    if (waitResult == WAIT_FAILED) {
        printf("WaitForMultipleObjects failed (%d)\n", GetLastError());
    }

    for (int i = 0; i < THREAD_COUNT; i++) {
        if (!CloseHandle(threads[i])) {
            printf("CloseHandle failed for thread %d (%d)\n", i, GetLastError());
        }
    }
    

    printf("Final Var value: %d\n", Var);

    return 0;
}