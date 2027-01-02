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

#include "InputFusion.h"
#include <SDL3/SDL.h>
#include <atomic>
#include "event.h"
#include "version.h"
#ifdef _WIN32
  #include "detours.h"
#endif

namespace {
    Event InputFusion_SDL_Init_Signal;
    Event InputFusion_SDL_Quit_Signal;
    std::atomic<bool> InputFusion_SDL_Event_Loop(true);
    constexpr auto INPUTFUSION_SDL_EVENT_LOOP_DELAY = 10;
}

void InputFusion_SDL_SetHints() {
    #ifdef _WIN32
        SDL_SetHint(SDL_HINT_JOYSTICK_DIRECTINPUT, "1");                  // Dinput8
        SDL_SetHint(SDL_HINT_XINPUT_ENABLED, "1");                        // Xinput
        SDL_SetHint(SDL_HINT_JOYSTICK_GAMEINPUT, "1");                    // GameInput
        //SDL_SetHint(SDL_HINT_JOYSTICK_WGI, "1");                        // WGI (WinRT) | Removed in SDL 3.6
        //SDL_SetHint(SDL_HINT_JOYSTICK_RAWINPUT, "0");                   // Raw Input   | Removed in SDL 3.6
        //SDL_SetHint(SDL_HINT_JOYSTICK_RAWINPUT_CORRELATE_XINPUT, "1");  // Raw input pulls data from WGI or XInput  
                                                                          // Removed in SDL 3.6
    #endif
    SDL_SetHint(SDL_HINT_JOYSTICK_HIDAPI, "1");                           // HID
    #ifdef _WIN32
        SDL_SetHint(SDL_HINT_JOYSTICK_HIDAPI_XBOX, "0");                  // HID back end isn't functional on Windows
                                                                          // https://github.com/libsdl-org/SDL/issues/7068
    #else
        SDL_SetHint(SDL_HINT_JOYSTICK_HIDAPI_XBOX, "1");
    #endif
    SDL_SetHint(SDL_HINT_JOYSTICK_HIDAPI_PS3, "1");
    SDL_SetHint(SDL_HINT_JOYSTICK_HIDAPI_PS4, "1");
    SDL_SetHint(SDL_HINT_JOYSTICK_HIDAPI_PS5, "1");
    SDL_SetHint(SDL_HINT_JOYSTICK_ENHANCED_REPORTS, "1");

    
    //SDL_SetHint(SDL_HINT_JOYSTICK_THREAD, "1");                       // Xbox controllers Raw input (SDL is not running in the main thread)
                                                                        // Removed in SDL 3.6, superseded by `SDL_HINT_JOYSTICK_ASYNC`                                                                 
    SDL_SetHint(SDL_HINT_JOYSTICK_ASYNC, "0");                          // Will this have adverse effect to our signal thread sync when enabled?
                                                                        // https://github.com/libsdl-org/SDL/issues/15403
                                                                        // https://github.com/libsdl-org/SDL/issues/16951

    //SDL_SetHint(SDL_HINT_JOYSTICK_DSU, "1");                          // DualShock UDP (DS4Windows, BetterJoy, etc.)
                                                                        // https://github.com/libsdl-org/SDL/pull/14353
                                                                        // SDL 3.6                                                                     
}

bool InputFusion_SDL_Init() {
    SDL_SetAppMetadataProperty(SDL_PROP_APP_METADATA_NAME_STRING, VER_PRODUCTNAME_STR);
    SDL_SetAppMetadataProperty(SDL_PROP_APP_METADATA_VERSION_STRING, VER_FILEVERSION_STR);
    SDL_SetAppMetadataProperty(SDL_PROP_APP_METADATA_CREATOR_STRING, VER_COMPANYNAME_STR);
    SDL_SetAppMetadataProperty(SDL_PROP_APP_METADATA_COPYRIGHT_STRING, VER_LEGALCOPYRIGHT_STR);
    SDL_SetAppMetadataProperty(SDL_PROP_APP_METADATA_URL_STRING, VER_COMPANYDOMAIN_STR);
    SDL_SetAppMetadataProperty(SDL_PROP_APP_METADATA_IDENTIFIER_STRING, "com.xan105.XGameInput");

    if (!SDL_Init(SDL_INIT_GAMEPAD)) {
        InputFusion_SDL_Init_Signal.Set();
        return false;
    }
    InputFusion_SDL_Init_Signal.Set();
    return true;
}

void InputFusion_SDL_Quit() {
    SDL_Quit();
    InputFusion_SDL_Quit_Signal.Set();
}

void InputFusion_SDL_EventLoop() {
    SDL_Event event;
    while (InputFusion_SDL_Event_Loop) {
        while (SDL_PollEvent(&event)) {
            switch (event.type) {
                case SDL_EVENT_GAMEPAD_ADDED: {
                    SDL_JoystickID id = event.gdevice.which;
                    SDL_Gamepad* gamepad = SDL_OpenGamepad(id);
                    break;
                }
                case SDL_EVENT_GAMEPAD_REMOVED: {
                    SDL_JoystickID id = event.gdevice.which;
                    SDL_Gamepad* gamepad = SDL_GetGamepadFromID(id);
                    if (gamepad != nullptr) {
                        SDL_CloseGamepad(gamepad);
                    }
                    break;
                }
                case SDL_EVENT_QUIT: {
                    InputFusion_SDL_Event_Loop = false;
                    break;
                }
            }
        }
        SDL_Delay(INPUTFUSION_SDL_EVENT_LOOP_DELAY); // Prevent this loop from consuming too much CPU
    }
}

void InputFusion_SDL_WaitReady() {
    if (!(SDL_WasInit(SDL_INIT_GAMEPAD) & SDL_INIT_GAMEPAD)) {
        InputFusion_SDL_Init_Signal.Wait();
        SDL_Delay(INPUTFUSION_SDL_EVENT_LOOP_DELAY);
    }
}

void InputFusion_SDL_CloseGamepads() {
    int count = 0;

    SDL_JoystickID* gamepads = SDL_GetGamepads(&count);
    if (gamepads == nullptr) return;

    for (int i = 0; i < count; i++) {
        SDL_JoystickID id = gamepads[i];
        SDL_Gamepad* gamepad = SDL_GetGamepadFromID(id);
        if (gamepad == nullptr) continue;
        SDL_SetGamepadPlayerIndex(gamepad, -1); // Turn off player light
        if (SDL_GetGamepadType(gamepad) == SDL_GAMEPAD_TYPE_PS4) {
            SDL_SetGamepadLED(gamepad, 10, 20, 20); // Not the exact default color (no player) but close enough
        }
        SDL_CloseGamepad(gamepad);
    }
    SDL_free(gamepads);
}

void InputFusion_Start() {
    #ifdef _DEBUG
        SDL_SetLogPriorities(SDL_LOG_PRIORITY_DEBUG);
    #endif
    #ifdef _WIN32
        InputFusion_Detours_SetHooks();
    #endif
    InputFusion_SDL_SetHints();
    if (InputFusion_SDL_Init()) {
        InputFusion_SDL_EventLoop();
        InputFusion_SDL_CloseGamepads();
    }
    InputFusion_SDL_Quit();
}

void InputFusion_Exit() {
    InputFusion_SDL_Event_Loop = false;
    InputFusion_SDL_Quit_Signal.Wait(1000);
}