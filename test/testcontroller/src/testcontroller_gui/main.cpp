/*
Port of `raylib [core] example - input gamepad` with XGameInput

The source code of this example, unless otherwise noted, falls under the zlib/libpng license
which is different(more permissive) than XGameInput's and InputFusion's license (LGPL3).

Copyright (c) 2013-2027 Ramon Santamaria (@raysan5)
Copyright (c) Anthony Beaumont
*/

#pragma once
#include <raylib.h>
#include "raymath.h"
#include <cmath>
#include <algorithm>
#include <XGameInput.h>
#pragma comment(lib, "XGameInput.lib")

const char* GetGamepadTypeName(XGAMEINPUT_GAMEPAD_TYPE type)
{
    switch (type)
    {
      case XGAMEINPUT_GAMEPAD_TYPE_UNKNOWN:     return "Unknown Controller";
      case XGAMEINPUT_GAMEPAD_TYPE_XBOX360:     return "Xbox 360";
      case XGAMEINPUT_GAMEPAD_TYPE_XBOXONE:     return "Xbox One";
      case XGAMEINPUT_GAMEPAD_TYPE_PS3:         return "SIXAXIS (PlayStation 3)";
      case XGAMEINPUT_GAMEPAD_TYPE_PS4:         return "DualShock 4 (PlayStation 4)";
      case XGAMEINPUT_GAMEPAD_TYPE_PS5:         return "DualSense (PlayStation 5)";
      case XGAMEINPUT_GAMEPAD_TYPE_SWITCH_PRO:  return "Nintendo Switch Pro";
      case XGAMEINPUT_GAMEPAD_TYPE_STEAM:       return "Steam Controller";
      default:                                  return "Generic Controller";
    }
}

const char* GetBatteryStateName(XGAMEINPUT_BATTERY_STATE state)
{
    switch (state)
    {
        case XGAMEINPUT_BATTERY_STATE_UNKNOWN:      return "Unknown";
        case XGAMEINPUT_BATTERY_STATE_CHARGED:      return "Charged";
        case XGAMEINPUT_BATTERY_STATE_CHARGING:     return "Charging";
        case XGAMEINPUT_BATTERY_STATE_DISCHARGING:  return "Discharging";
        default:                                    return "Unrecognized";
    }
}

void ApplyRadialDeadzone(float& x, float& y)
{
    const float magnitude = std::sqrt(x * x + y * y);

    if (magnitude <= XGAMEINPUT_GAMEPAD_STICK_DEADZONE)
    {
        x = 0.0f;
        y = 0.0f;
        return;
    }
    const float remappedMagnitude = (magnitude - XGAMEINPUT_GAMEPAD_STICK_DEADZONE) / (1.0f - XGAMEINPUT_GAMEPAD_STICK_DEADZONE);
    const float scale = remappedMagnitude / magnitude;
    
    x *= scale;
    y *= scale;
}

void DrawDS4DpadButton(float x, float y, float size, float angleDeg, Color color)
{
    constexpr int vertexCount = 11;
    
    const Vector2 shape[vertexCount] = {
        { 0.24f, 0.04f },
        { 0.76f, 0.04f },
        { 0.93f, 0.13f },
        { 0.97f, 0.25f },
        { 0.96f, 0.68f },
        { 0.85f, 0.80f },
        { 0.50f, 1.00f },
        { 0.15f, 0.80f },
        { 0.04f, 0.68f },
        { 0.03f, 0.25f },
        { 0.07f, 0.13f }
    };

    const float width = size * 41.0f / 46.0f;
    const float height = size;

    const Vector2 center = {
        x + width * 0.5f,
        y + height * 0.5f
    };

    const float rad = angleDeg * DEG2RAD;
    const float cs = cosf(rad);
    const float sn = sinf(rad);

    Vector2 vertices[vertexCount];

    // Scale and rotate around the center.
    for (int i = 0; i < vertexCount; i++)
    {
        float px = shape[i].x * width - width * 0.5f;
        float py = shape[i].y * height - height * 0.5f;

        vertices[i] = {
            center.x + px * cs - py * sn,
            center.y + px * sn + py * cs
        };
    }

    // Fill polygon using triangle fan (CCW winding for raylib).
    for (int i = 0; i < vertexCount; i++)
    {
        int next = (i + 1) % vertexCount;

        DrawTriangle(
            center,
            vertices[next],
            vertices[i],
            color
        );
    }
}

bool DrawButton(Rectangle bounds, const char *text, Color color)
{
    Vector2 mouse = GetMousePosition();

    bool hovered = CheckCollisionPointRec(mouse, bounds);

    // Change color when hovering
    Color drawColor = hovered ? ColorBrightness(color, 0.2f) : color;

    DrawRectangleRec(bounds, drawColor);

    // Center the text
    int textWidth = MeasureText(text, 20);

    DrawText(
        text,
        static_cast<int>(roundf(bounds.x + (bounds.width - textWidth) / 2)),
        static_cast<int>(roundf(bounds.y + (bounds.height - 20) / 2)),
        20,
        WHITE
    );

    // Return true when clicked
    return hovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

int main()
{
        const int screenWidth = 800;
        const int screenHeight = 450;
        SetConfigFlags(FLAG_MSAA_4X_HINT);  // Set MSAA 4X hint before windows creation

        InitWindow(screenWidth, screenHeight, "Testcontroller (GUI)");

        Image icon = LoadImage("./assets/icon.png");
        SetWindowIcon(icon);
        UnloadImage(icon);

        Texture2D texPs3Pad = LoadTexture("./assets/ps3.png");
        Texture2D texPs4Pad = LoadTexture("./assets/ps4.png");
        Texture2D texXboxPad = LoadTexture("./assets/xbox.png");

        SetTargetFPS(60);
        uint32_t playerIndex = 0;

        // Main game loop
        while (!WindowShouldClose())    // Detect window close button or ESC key
        {
            BeginDrawing();
            ClearBackground(RAYWHITE);

            XGAMEINPUT_GAMEPAD gamepad{};
            if (XGameInputGetState(playerIndex, &gamepad) == XGAMEINPUT_SUCCESS)
                // Gamepad connected
            {

                Rectangle VibrationBtn = { screenWidth - 110, screenHeight - 45, 100, 40 };
                if (DrawButton(VibrationBtn, "Rumble", GRAY))
                {
                    XGAMEINPUT_VIBRATION vibration{
                      .LeftMotorSpeed    = 0.50f,
                      .RightMotorSpeed   = 0.25f,
                      .Duration          = 1000
                    };
                    XGameInputSetState(playerIndex, &vibration);
                }
                       
                XGAMEINPUT_CAPABILITIES caps{};
                if (XGameInputGetCapabilities(playerIndex, &caps) == XGAMEINPUT_SUCCESS) {
                    DrawText(TextFormat("GAMEPAD %d: %s", playerIndex, GetGamepadTypeName(caps.Type)), 10, 10, 10, BLACK);
                }

                // Get axis values
                float leftStickX = gamepad.StickLeftX;
                float leftStickY = gamepad.StickLeftY;
                float rightStickX = gamepad.StickRightX;
                float rightStickY = gamepad.StickRightY;
                float leftTrigger = gamepad.TriggerLeft;
                float rightTrigger = gamepad.TriggerRight;
                
                // Deadzones
                ApplyRadialDeadzone(leftStickX, leftStickY);
                ApplyRadialDeadzone(rightStickX, rightStickY);

                if (caps.Type == XGAMEINPUT_GAMEPAD_TYPE_XBOX360 ||
                    caps.Type == XGAMEINPUT_GAMEPAD_TYPE_XBOXONE)
                {
                    DrawTexture(texXboxPad, 0, 0, DARKGRAY);

                    // Draw buttons: xbox home
                    if (gamepad.Buttons & XGAMEINPUT_BUTTON_GUIDE) DrawCircle(394, 89, 19, RED);

                    // Draw buttons: basic
                    if (gamepad.Buttons & XGAMEINPUT_BUTTON_START) DrawCircle(436, 150, 9, RED);
                    if (gamepad.Buttons & XGAMEINPUT_BUTTON_SELECT) DrawCircle(352, 150, 9, RED);
                    if (gamepad.Buttons & XGAMEINPUT_BUTTON_WEST) DrawCircle(501, 151, 15, BLUE);
                    if (gamepad.Buttons & XGAMEINPUT_BUTTON_SOUTH) DrawCircle(536, 187, 15, LIME);
                    if (gamepad.Buttons & XGAMEINPUT_BUTTON_EAST) DrawCircle(572, 151, 15, MAROON);
                    if (gamepad.Buttons & XGAMEINPUT_BUTTON_NORTH) DrawCircle(536, 115, 15, GOLD);

                    // Draw buttons: d-pad
                    DrawRectangle(317, 202, 19, 71, BLACK);
                    DrawRectangle(293, 228, 69, 19, BLACK);
                    if (gamepad.Buttons & XGAMEINPUT_BUTTON_DPAD_UP) DrawRectangle(317, 202, 19, 26, RED);
                    if (gamepad.Buttons & XGAMEINPUT_BUTTON_DPAD_DOWN) DrawRectangle(317, 202 + 45, 19, 26, RED);
                    if (gamepad.Buttons & XGAMEINPUT_BUTTON_DPAD_LEFT) DrawRectangle(292, 228, 25, 19, RED);
                    if (gamepad.Buttons & XGAMEINPUT_BUTTON_DPAD_RIGHT) DrawRectangle(292 + 44, 228, 26, 19, RED);

                    // Draw buttons: left-right back
                    if (gamepad.Buttons & XGAMEINPUT_BUTTON_LEFT_SHOULDER) DrawCircle(259, 61, 20, RED);
                    if (gamepad.Buttons & XGAMEINPUT_BUTTON_RIGHT_SHOULDER) DrawCircle(536, 61, 20, RED);

                    // Draw axis: left joystick
                    Color leftGamepadColor = BLACK;
                    if (gamepad.Buttons & XGAMEINPUT_BUTTON_LEFT_STICK) leftGamepadColor = RED;
                    DrawCircle(259, 152, 39, BLACK);
                    DrawCircle(259, 152, 34, LIGHTGRAY);
                    DrawCircle(259 + (int)(leftStickX * 20), 152 + (int)(leftStickY * 20), 25, leftGamepadColor);

                    // Draw axis: right joystick
                    Color rightGamepadColor = BLACK;
                    if (gamepad.Buttons & XGAMEINPUT_BUTTON_RIGHT_STICK) rightGamepadColor = RED;
                    DrawCircle(461, 237, 38, BLACK);
                    DrawCircle(461, 237, 33, LIGHTGRAY);
                    DrawCircle(461 + (int)(rightStickX * 20), 237 + (int)(rightStickY * 20), 25, rightGamepadColor);

                    // Draw axis: left-right triggers
                    DrawRectangle(170, 30, 15, 70, GRAY);
                    DrawRectangle(604, 30, 15, 70, GRAY);
                    DrawRectangle(170, 30, 15, (int)(((1 + leftTrigger) / 2) * 70), RED);
                    DrawRectangle(604, 30, 15, (int)(((1 + rightTrigger) / 2) * 70), RED);

                    DrawText(TextFormat("LT: %02.02f", leftTrigger), 10, 40, 10, BLACK);
                    DrawText(TextFormat("RT: %02.02f", rightTrigger), 10, 60, 10, BLACK);
                }
                else if (caps.Type == XGAMEINPUT_GAMEPAD_TYPE_PS3)
                {
                    DrawTexture(texPs3Pad, 0, 0, DARKGRAY);

                    // Draw buttons: ps
                    if (gamepad.Buttons & XGAMEINPUT_BUTTON_GUIDE) DrawCircle(396, 222, 13, RED);

                    // Draw buttons: basic
                    if (gamepad.Buttons & XGAMEINPUT_BUTTON_SELECT) DrawRectangle(328, 170, 32, 13, RED);
                    if (gamepad.Buttons & XGAMEINPUT_BUTTON_START) DrawTriangle({ 436, 168 }, { 436, 185 }, { 464, 177 }, RED);
                    if (gamepad.Buttons & XGAMEINPUT_BUTTON_NORTH) DrawCircle(557, 144, 13, LIME);
                    if (gamepad.Buttons & XGAMEINPUT_BUTTON_EAST) DrawCircle(586, 173, 13, RED);
                    if (gamepad.Buttons & XGAMEINPUT_BUTTON_SOUTH) DrawCircle(557, 203, 13, VIOLET);
                    if (gamepad.Buttons & XGAMEINPUT_BUTTON_WEST) DrawCircle(527, 173, 13, PINK);

                    // Draw buttons: d-pad
                    DrawRectangle(225, 132, 24, 84, BLACK);
                    DrawRectangle(195, 161, 84, 25, BLACK);
                    if (gamepad.Buttons & XGAMEINPUT_BUTTON_DPAD_UP) DrawRectangle(225, 132, 24, 29, RED);
                    if (gamepad.Buttons & XGAMEINPUT_BUTTON_DPAD_DOWN) DrawRectangle(225, 132 + 54, 24, 30, RED);
                    if (gamepad.Buttons & XGAMEINPUT_BUTTON_DPAD_LEFT) DrawRectangle(195, 161, 30, 25, RED);
                    if (gamepad.Buttons & XGAMEINPUT_BUTTON_DPAD_RIGHT) DrawRectangle(195 + 54, 161, 30, 25, RED);

                    // Draw buttons: left-right back buttons
                    if (gamepad.Buttons & XGAMEINPUT_BUTTON_LEFT_SHOULDER) DrawCircle(239, 82, 20, RED);
                    if (gamepad.Buttons & XGAMEINPUT_BUTTON_RIGHT_SHOULDER) DrawCircle(557, 82, 20, RED);

                    // Draw axis: left joystick
                    Color leftGamepadColor = BLACK;
                    if (gamepad.Buttons & XGAMEINPUT_BUTTON_LEFT_STICK) leftGamepadColor = RED;
                    DrawCircle(319, 255, 35, BLACK);
                    DrawCircle(319, 255, 31, LIGHTGRAY);
                    DrawCircle(319 + (int)(leftStickX * 20), 255 + (int)(leftStickY * 20), 25, leftGamepadColor);

                    // Draw axis: right joystick
                    Color rightGamepadColor = BLACK;
                    if (gamepad.Buttons & XGAMEINPUT_BUTTON_RIGHT_STICK) rightGamepadColor = RED;
                    DrawCircle(475, 255, 35, BLACK);
                    DrawCircle(475, 255, 31, LIGHTGRAY);
                    DrawCircle(475 + (int)(rightStickX * 20), 255 + (int)(rightStickY * 20), 25, rightGamepadColor);

                    // Draw axis: left-right triggers
                    DrawRectangle(169, 48, 15, 70, GRAY);
                    DrawRectangle(611, 48, 15, 70, GRAY);
                    DrawRectangle(169, 48, 15, (int)(((1 + leftTrigger) / 2) * 70), RED);
                    DrawRectangle(611, 48, 15, (int)(((1 + rightTrigger) / 2) * 70), RED);
                }
                else if (caps.Type == XGAMEINPUT_GAMEPAD_TYPE_PS4 ||
                         caps.Type == XGAMEINPUT_GAMEPAD_TYPE_PS5)
                {
                    DrawTexture(texPs4Pad, 0, 0, DARKGRAY);
                    
                    // Draw known player colors on the LED bar
                    Color playerIndexColors[4] = {
                        ColorAlpha(BLUE, 0.7f),
                        ColorAlpha(RED, 0.7f),
                        ColorAlpha(GREEN, 0.7f),
                        ColorAlpha(PINK, 0.7f)
                    };
                    if (playerIndex >= 0 && playerIndex < 4) {
                        DrawRectangleRounded({ 322, 98, 156, 6 }, 1.0f, 4, playerIndexColors[playerIndex]);
                    }

                    // Draw buttons: ps (central Home button below touchpad)
                    if (gamepad.Buttons & XGAMEINPUT_BUTTON_GUIDE) DrawCircle(400, 248, 14, RED);

                    // Draw buttons: SHARE (pill on left of touchpad) & OPTIONS (pill on right of touchpad)
                    if (gamepad.Buttons & XGAMEINPUT_BUTTON_SELECT) DrawRectangleRounded({ 279, 97, 20, 32 }, 0.8f, 4, RED);
                    if (gamepad.Buttons & XGAMEINPUT_BUTTON_START) DrawRectangleRounded({ 501, 97, 20, 32 }, 0.8f, 4, RED);

                    // Draw touchpad: click and fingers
                    Rectangle touchpadRect = { 318, 110, 164, 70 };
                    if (gamepad.Buttons & XGAMEINPUT_BUTTON_TOUCHPAD) DrawRectangleRounded(touchpadRect, 0.15f, 4, ColorAlpha(RED, 0.7f));

                    // Fingers coord
                    XGAMEINPUT_TOUCHPAD touchpad{};
                    if (XGameInputGetTouchpad(playerIndex, 0, &touchpad) == XGAMEINPUT_SUCCESS) {
                        const uint8_t count = (std::min)(touchpad.FingerCount, static_cast<uint8_t>(XGAMEINPUT_TOUCHPAD_MAX_FINGERS));
                        for (uint8_t i = 0; i < count; ++i)
                        {
                            const auto& finger = touchpad.Fingers[i];
                            if (!finger.Down) continue;
                            const float fingerX = touchpadRect.x + finger.X * touchpadRect.width;
                            const float fingerY = touchpadRect.y + finger.Y * touchpadRect.height;
                            DrawCircle(static_cast<int>(fingerX), static_cast<int>(fingerY), 10.0f, RED);
                        }
                    }

                    // Draw buttons: basic face buttons (Triangle, Circle, Cross, Square)
                    if (gamepad.Buttons & XGAMEINPUT_BUTTON_NORTH) DrawCircle(571, 130, 18, GREEN);     // Triangle
                    if (gamepad.Buttons & XGAMEINPUT_BUTTON_EAST) DrawCircle(610, 168, 18, RED);        // Circle
                    if (gamepad.Buttons & XGAMEINPUT_BUTTON_WEST) DrawCircle(533, 168, 18, PINK);       // Square
                    if (gamepad.Buttons & XGAMEINPUT_BUTTON_SOUTH) DrawCircle(571, 207, 18, BLUE);      // Cross

                    // Draw buttons: d-pad
                    if (gamepad.Buttons & XGAMEINPUT_BUTTON_DPAD_UP) DrawDS4DpadButton(213, 125, 36, 0, RED);
                    if (gamepad.Buttons & XGAMEINPUT_BUTTON_DPAD_DOWN) DrawDS4DpadButton(213, 176, 36, 180, RED);
                    if (gamepad.Buttons & XGAMEINPUT_BUTTON_DPAD_LEFT) DrawDS4DpadButton(187, 151, 36, 270, RED);
                    if (gamepad.Buttons & XGAMEINPUT_BUTTON_DPAD_RIGHT) DrawDS4DpadButton(239, 151, 36, 90, RED);

                    // Draw buttons: left-right shoulder buttons (L1 / R1)
                    if (gamepad.Buttons & XGAMEINPUT_BUTTON_LEFT_SHOULDER) DrawCircle(235, 68, 18, RED);
                    if (gamepad.Buttons & XGAMEINPUT_BUTTON_RIGHT_SHOULDER) DrawCircle(567, 68, 18, RED);

                    // Draw axis: left joystick
                    Color leftGamepadColor = BLACK;
                    if (gamepad.Buttons & XGAMEINPUT_BUTTON_LEFT_STICK) leftGamepadColor = RED;
                    DrawCircle(311, 244, 35, BLACK);
                    DrawCircle(311, 244, 31, LIGHTGRAY);
                    DrawCircle(311 + (int)(leftStickX * 20), 244 + (int)(leftStickY * 20), 25, leftGamepadColor);

                    // Draw axis: right joystick
                    Color rightGamepadColor = BLACK;
                    if (gamepad.Buttons & XGAMEINPUT_BUTTON_RIGHT_STICK) rightGamepadColor = RED;
                    DrawCircle(487, 244, 35, BLACK);
                    DrawCircle(487, 244, 31, LIGHTGRAY);
                    DrawCircle(487 + (int)(rightStickX * 20), 244 + (int)(rightStickY * 20), 25, rightGamepadColor);

                    // Draw axis: left-right triggers (L2 / R2 upper outer edges)
                    DrawRectangle(150, 48, 15, 65, GRAY);
                    DrawRectangle(635, 48, 15, 65, GRAY);
                    DrawRectangle(150, 48, 15, (int)(((1 + leftTrigger) / 2) * 65), RED);
                    DrawRectangle(635, 48, 15, (int)(((1 + rightTrigger) / 2) * 65), RED);
                    DrawText(TextFormat("L2: %02.02f", leftTrigger), 108, 70, 10, BLACK);
                    DrawText(TextFormat("R2: %02.02f", rightTrigger), 655, 70, 10, BLACK);

                    // Draw Info
                    DrawText(TextFormat("VID: 0x%04X", caps.VendorId), 10, 30, 10, BLACK);
                    DrawText(TextFormat("PID: 0x%04X", caps.ProductId), 10, 50, 10, BLACK);
                    if (caps.Flags & XGAMEINPUT_IS_WIRELESS) {
                        XGAMEINPUT_BATTERY_INFORMATION battery{};
                        if (XGameInputGetBatteryInfo(playerIndex, &battery) == XGAMEINPUT_SUCCESS) {
                            DrawText(TextFormat("Battery: %u%%", battery.Percent), 10, screenHeight - 40, 10, BLACK);
                            DrawText(TextFormat("State: %s", GetBatteryStateName(battery.State)), 10, screenHeight - 20 , 10, BLACK);
                        }
                    }

                    // Button Turn off
                    if (caps.Flags & XGAMEINPUT_IS_WIRELESS) {
                        Rectangle TurnOffBtn = { screenWidth - 110, screenHeight - 90, 100, 40 };
                        if (DrawButton(TurnOffBtn, "Turn off", GRAY))
                        {
                            XGameInputTurnOff(playerIndex);
                        }
                    }

                }
            }
            else
            {
                DrawText(TextFormat("GAMEPAD %d: NOT DETECTED", playerIndex), 10, 10, 10, GRAY);
                DrawTexture(texXboxPad, 0, 0, LIGHTGRAY);
            }
            EndDrawing();
        }
        UnloadTexture(texPs3Pad);
        UnloadTexture(texPs4Pad);
        UnloadTexture(texXboxPad);

        CloseWindow();
        return 0;
}