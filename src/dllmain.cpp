/*
Copyright (c) Anthony Beaumont
This source code is licensed under the GNU LESSER GENERAL PUBLIC LICENSE Version 3
found in the LICENSE file in the root directory of this source tree.

XGameInput source: https://github.com/xan105/XGameInput.git
Mirror: https://download.xan105.com/XGameInput/Source%20code.zip

Credits:
--------
This file is based upon the original source code of
[InputFusion](https://github.com/xan105/InputFusion)
distributed under the GNU LESSER GENERAL PUBLIC LICENSE Version 3.
*/

#include "dllmain.h"
#include "InputFusion.h"

#ifdef _WIN32
// Windows

static DWORD WINAPI Bootstrap(LPVOID lpReserved) {
    InputFusion_Start();
    return 0;
}

BOOL APIENTRY DllMain(HMODULE hModule, DWORD  ul_reason_for_call, LPVOID lpReserved) {
    switch (ul_reason_for_call)
    {
        case DLL_PROCESS_ATTACH: {
            DisableThreadLibraryCalls(hModule);
            HANDLE hThread = CreateThread(nullptr, 0, Bootstrap, hModule, 0, nullptr);
            if (hThread) {
                CloseHandle(hThread);
            }
            break;
        }
    }
    return TRUE;
}

#else
// Linux

static void* Bootstrap(void* lpReserved) {
    InputFusion_Start();
    return nullptr;
}

__attribute__((constructor)) static void DllMain() {
    pthread_t pThread;
    if (pthread_create(&pThread, nullptr, Bootstrap, nullptr) == 0) {
        pthread_detach(pThread);
    }
}
#endif