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

#pragma once

#ifdef _WIN32
// Windows

#define WIN32_LEAN_AND_MEAN 
#include <Windows.h>

static DWORD WINAPI Bootstrap(LPVOID lpReserved);
BOOL APIENTRY DllMain(HMODULE hModule, DWORD  ul_reason_for_call, LPVOID lpReserved);

#else
// Linux

#include <cstdlib>
#include <pthread.h>

static void* Bootstrap(void* lpReserved);
__attribute__((constructor)) static void DllMain();

#endif