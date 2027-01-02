/*
Copyright (c) Anthony Beaumont
This source code is licensed under the GNU LESSER GENERAL PUBLIC LICENSE Version 3
found in the LICENSE file in the root directory of this source tree.

The following ressources were used as reference:

- Community data for HID report
  https://controllers.fandom.com/wiki/Sony_DualShock_4

NB: This code is at the moment still untested on real hardware.
*/

#pragma once
#include <SDL3/SDL.h>
#include <cstdint>

namespace dualshock4 {

    constexpr uint16_t VID_SONY   = 0x054C;
    constexpr uint16_t PID_SONYWA = 0x0BA0;   // Sony DUALSHOCK 4 USB Wireless Adaptor
    constexpr uint16_t PID_DS4_V1 = 0x05C4;
    constexpr uint16_t PID_DS4_V2 = 0x09CC;

    bool TurnOffBluetooth(SDL_Gamepad* gamepad);    
}