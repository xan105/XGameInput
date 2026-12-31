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

void InputFusion_SDL_SetHints();
bool InputFusion_SDL_Init();
void InputFusion_SDL_Quit();
void InputFusion_SDL_EventLoop();
void InputFusion_SDL_WaitReady();
void InputFusion_SDL_CloseGamepads();
void InputFusion_Start();
void InputFusion_Exit();