/*
Copyright (c) Anthony Beaumont
This source code is licensed under the GNU LESSER GENERAL PUBLIC LICENSE Version 3
found in the LICENSE file in the root directory of this source tree.

The following ressources were used as reference:

- https://controllers.fandom.com/wiki/Sony_DualShock_4

NB: This code is at the moment still untested on real hardware.
*/

#include "dualshock4.h"
#include <SDL3/SDL_hidapi.h>
#include <array>

namespace dualshock4 {

    bool DisconnectBluetooth(SDL_Gamepad* gamepad)
    {
        if (gamepad == nullptr) {
            return false;
        }

        SDL_GamepadType type = SDL_GetGamepadType(gamepad);
        if (type != SDL_GAMEPAD_TYPE_PS4) {
            return false;
        }

        const uint16_t VID = SDL_GetGamepadVendor(gamepad);
        const uint16_t PID = SDL_GetGamepadProduct(gamepad);
        if (VID != VID_SONY) {
          return false;
        }
        
        SDL_JoystickConnectionState connectionState = SDL_GetGamepadConnectionState(gamepad);
        if (connectionState == SDL_JOYSTICK_CONNECTION_WIRED && PID != PID_SONYWA) {
            return false;
        }
        else if (connectionState != SDL_JOYSTICK_CONNECTION_WIRELESS) {
            return false;
        }

        const char* path = SDL_GetGamepadPath(gamepad);
        if (path == nullptr) {
            return false;
        }

        SDL_hid_device* device = SDL_hid_open_path(path);
        if (device == nullptr) {
            return false;
        }

        bool result = false;
        switch(PID)
        {
          case PID_SONYWA: {  // Sony DUALSHOCK 4 USB Wireless Adaptor
            std::array<uint8_t, 17> report{};
            report[0] = 0xE2;  // Report ID   
            report[1] = 0x02;  // Disconnect command
            result = (SDL_hid_send_feature_report(device, report.data(), report.size()) == static_cast<int>(report.size());
            break;
          }
          case PID_DS4_V1:
          case PID_DS4_V2: {
            // Bluetooth Feature Write (omitting 0x53 header)
            std::array<uint8_t, 48> report{};
            report[0]  = 0x08; // Report ID
            report[1]  = 0x02; // Power off command
            report[44] = 0xE0; // CRC32 of [0x53, 0x08, 0x02, 0x00...0x00]
            report[45] = 0xEF;
            report[46] = 0xA2;
            report[47] = 0x23;
            result = (SDL_hid_send_feature_report(device, report.data(), report.size()) == static_cast<int>(report.size());
            break;
          }
        }

        SDL_hid_close(device);
        return result;
    }
}