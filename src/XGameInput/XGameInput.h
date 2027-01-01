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
#include <stdint.h>
#ifndef __cplusplus
    #include <stdbool.h>
#endif

#ifdef _WIN32
    #ifdef _MSC_VER
        #define XGAMEINPUT_API __stdcall
    #else
        #define XGAMEINPUT_API __attribute__((stdcall))
    #endif
#else
    #define XGAMEINPUT_API
#endif

#define XGAMEINPUT_SUCCESS                         0            // The operation completed successfully.
#define XGAMEINPUT_ERROR_BAD_ARGUMENTS             160          // One or more arguments are not correct.
#define XGAMEINPUT_ERROR_DEVICE_NOT_CONNECTED      1167         // The device is not connected.

#define XGAMEINPUT_PLAYER_MAX                      8            // Maximum number of supported controllers.
#define XGAMEINPUT_TOUCHPAD_MAX_FINGERS            5            // Maximum supported simultaneous fingers on a touchpad.
#define XGAMEINPUT_MOTION_SENSORS_AXIS             3            // X,Y,Z

#define XGAMEINPUT_BUTTON_SOUTH                    (1u << 0)    // Bottom face button (e.g. Xbox A button, Playstation 🗙).
#define XGAMEINPUT_BUTTON_EAST                     (1u << 1)    // Right face button (e.g. Xbox B button, Playstation ●).
#define XGAMEINPUT_BUTTON_WEST                     (1u << 2)    // Left face button (e.g. Xbox X button, Playstation ■).
#define XGAMEINPUT_BUTTON_NORTH                    (1u << 3)    // Top face button (e.g. Xbox Y button, Playstation ▲).
#define XGAMEINPUT_BUTTON_SELECT                   (1u << 4)    // Also known as the "Back" button.
#define XGAMEINPUT_BUTTON_GUIDE                    (1u << 5)    // The large, central button located in the middle of your controller. Often referred to as the Xbox button, the PlayStation/PS button, or the Steam button.
#define XGAMEINPUT_BUTTON_START                    (1u << 6)
#define XGAMEINPUT_BUTTON_LEFT_STICK               (1u << 7)    // Also known as "L3" on Playstation controller.
#define XGAMEINPUT_BUTTON_RIGHT_STICK              (1u << 8)    // Also known as "R3" on Playstation controller.
#define XGAMEINPUT_BUTTON_LEFT_SHOULDER            (1u << 9)    // Also known as "L1" on Playstation controller.
#define XGAMEINPUT_BUTTON_RIGHT_SHOULDER           (1u << 10)   // Also known as "L2" on Playstation controller.
#define XGAMEINPUT_BUTTON_DPAD_UP                  (1u << 11)
#define XGAMEINPUT_BUTTON_DPAD_DOWN                (1u << 12)
#define XGAMEINPUT_BUTTON_DPAD_LEFT                (1u << 13)
#define XGAMEINPUT_BUTTON_DPAD_RIGHT               (1u << 14)
#define XGAMEINPUT_BUTTON_RIGHT_PADDLE1            (1u << 15)   // Upper or primary paddle, under your right hand (e.g. Xbox Elite paddle P1, DualSense Edge RB button, Right Joy-Con SR button, Steam Controller R4 button).
#define XGAMEINPUT_BUTTON_LEFT_PADDLE1             (1u << 16)   // Upper or primary paddle, under your left hand (e.g. Xbox Elite paddle P3, DualSense Edge LB button, Left Joy-Con SL button, Steam Controller L4 button).
#define XGAMEINPUT_BUTTON_RIGHT_PADDLE2            (1u << 17)   // Lower or secondary paddle, under your right hand (e.g. Xbox Elite paddle P2, DualSense Edge right Fn button, Right Joy-Con SL button, Steam Controller R5 button).
#define XGAMEINPUT_BUTTON_LEFT_PADDLE2             (1u << 18)   // Lower or secondary paddle, under your left hand (e.g. Xbox Elite paddle P4, DualSense Edge left Fn button, Left Joy-Con SR button, Steam Controller L5 button).
#define XGAMEINPUT_BUTTON_TOUCHPAD                 (1u << 19)   // PS4/PS5 touchpad button.
#define XGAMEINPUT_BUTTON_MISC1                    (1u << 20)   // Additional button (e.g. Xbox Series X share button, PS5 microphone button, Nintendo Switch Pro capture button, Steam Controller QAM button, Amazon Luna microphone button, Google Stadia capture button).
#define XGAMEINPUT_BUTTON_MISC2                    (1u << 21)   // Additional button.
#define XGAMEINPUT_BUTTON_MISC3                    (1u << 22)   // Additional button (e.g. Nintendo GameCube left trigger click).
#define XGAMEINPUT_BUTTON_MISC4                    (1u << 23)   // Additional button (e.g. Nintendo GameCube right trigger click).
#define XGAMEINPUT_BUTTON_MISC5                    (1u << 24)   // Additional button.
#define XGAMEINPUT_BUTTON_MISC6                    (1u << 25)   // Additional button.

#define XGAMEINPUT_IS_WIRELESS                     (1u << 0)    // The gamepad is connected wirelessly.
#define XGAMEINPUT_HAS_RUMBLE                      (1u << 1)    // The gamepad is equipped with vibration motors.
#define XGAMEINPUT_HAS_TRIGGER_RUMBLE              (1u << 2)    // The gamepad is equipped with impulse triggers.
#define XGAMEINPUT_HAS_LED                         (1u << 3)    // The gamepad is equipped with a programmable LED (e.g. the light on the back of a PlayStation 4's DualShock 4 controller).
#define XGAMEINPUT_HAS_PLAYER_LED                  (1u << 4)    // The gamepad is equipped with a LED to indicate the player number.
#define XGAMEINPUT_HAS_TOUCHPAD                    (1u << 5)    // The gamepad is equipped with one or more touchpad.
#define XGAMEINPUT_HAS_ACCEL                       (1u << 6)    // The gamepad is equipped with one or more accelerometer.
#define XGAMEINPUT_HAS_GYRO                        (1u << 7)    // The gamepad is equipped with one or more gyroscope.
#define XGAMEINPUT_HAS_CAPSENSE_STICK              (1u << 8)    // The gamepad is equipped with one or more capacitive sensor activated by touching the top of an analog stick.
#define XGAMEINPUT_HAS_CAPSENSE_GRIP               (1u << 9)    // The gamepad is equipped with one or more capacitive sensor activated by gripping the handle of the controller (e.g. Steam controller Grip sense).

#define XGAMEINPUT_GAMEPAD_STICK_DEADZONE          0.05f        // (Optional) You may define your own deadzones for the sticks or you may use the provided deadzone value.
#define XGAMEINPUT_GAMEPAD_TRIGGER_THRESHOLD       0.12f        // (Optional) Value which a Trigger must be greater than to register as pressed. You may define your own value or you may use the provided value.

typedef enum _XGAMEINPUT_GAMEPAD_TYPE
{
    XGAMEINPUT_GAMEPAD_TYPE_UNKNOWN = 0,
    XGAMEINPUT_GAMEPAD_TYPE_XBOX360,
    XGAMEINPUT_GAMEPAD_TYPE_XBOXONE,
    XGAMEINPUT_GAMEPAD_TYPE_PS3,
    XGAMEINPUT_GAMEPAD_TYPE_PS4,
    XGAMEINPUT_GAMEPAD_TYPE_PS5,
    XGAMEINPUT_GAMEPAD_TYPE_SWITCH_PRO,
    XGAMEINPUT_GAMEPAD_TYPE_STEAM,
    XGAMEINPUT_GAMEPAD_TYPE_WII
} XGAMEINPUT_GAMEPAD_TYPE;

typedef enum _XGAMEINPUT_BATTERY_STATE
{
    XGAMEINPUT_BATTERY_STATE_UNKNOWN = 0,
    XGAMEINPUT_BATTERY_STATE_CHARGED,       
    XGAMEINPUT_BATTERY_STATE_CHARGING,
    XGAMEINPUT_BATTERY_STATE_DISCHARGING
} XGAMEINPUT_BATTERY_STATE;

typedef struct _XGAMEINPUT_GAMEPAD                              // Represents the current state of a controller (button press, axis and trigger values).
{
    uint32_t   Buttons;                                         // Bitmask of the device digital buttons. A set bit indicates that the corresponding button is pressed.
    float   TriggerLeft;                                        // The current normalized value of the left trigger. The value is between 0.0f (released) and 1.0f (fully pressed). 
                                                                // (Optional) The constant `XGAMEINPUT_GAMEPAD_TRIGGER_THRESHOLD` may be used as the value which a Trigger must be greater than to register as pressed.
    float   TriggerRight;                                       // The current normalized value of the right trigger. The value is between 0.0f (released) and 1.0f (fully pressed). 
                                                                // (Optional) The constant `XGAMEINPUT_GAMEPAD_TRIGGER_THRESHOLD` may be used as the value which a Trigger must be greater than to register as pressed.
    float   StickLeftX;                                         // Left stick X-axis normalized value. The value is between -1.0f (left) and 1.0f (right). A value of 0.0f is centered. 
                                                                // (Optional) The constant `XGAMEINPUT_GAMEPAD_STICK_DEADZONE` may be used as a positive and negative value to filter a stick input.
    float   StickLeftY;                                         // Left stick Y-axis normalized value. The value is between -1.0f (up) and 1.0f (down). A value of 0.0f is centered. 
                                                                // (Optional) The constant `XGAMEINPUT_GAMEPAD_STICK_DEADZONE` may be used as a positive and negative value to filter a stick input.
    float   StickRightX;                                        // Right stick X-axis normalized value. The value is between -1.0f (left) and 1.0f (right). A value of 0.0f is centered. 
                                                                // (Optional) The constant `XGAMEINPUT_GAMEPAD_STICK_DEADZONE` may be used as a positive and negative value to filter a stick input.   
    float   StickRightY;                                        // Right stick Y-axis normalized value. The value is between -1.0f (up) and 1.0f (down). A value of 0.0f is centered. 
                                                                // (Optional) The constant `XGAMEINPUT_GAMEPAD_STICK_DEADZONE` may be used as a positive and negative value to filter a stick input.
} XGAMEINPUT_GAMEPAD, *PXGAMEINPUT_GAMEPAD;

typedef struct _XGAMEINPUT_VIBRATION                            // Specifies motor speed levels of a controller.
{
    float       LeftMotorSpeed;                                 // Speed of the left motor, normalized 0 to 1. Zero signifies that the motor is not used at all, and 1.0f signifies that the motor is used at 100 percent.
    float       RightMotorSpeed;                                // Speed of the right motor, normalized 0 to 1. Zero signifies that the motor is not used at all, and 1.0f signifies that the motor is used at 100 percent.
    float       LeftTriggerSpeed;                               // Speed of the left trigger motor, normalized 0 to 1. Zero signifies that the motor is not used at all, and 1.0f signifies that the motor is used at 100 percent.
    float       RightTriggerSpeed;                              // Speed of the right trigger motor, normalized 0 to 1. Zero signifies that the motor is not used at all, and 1.0f signifies that the motor is used at 100 percent.
    uint32_t    Duration;                                       // Duration of the motor in milliseconds. Use 0 for manual control meaning you handle the reset of the motor and the associated timing yourself.
} XGAMEINPUT_VIBRATION, *PXGAMEINPUT_VIBRATION;

typedef struct _XGAMEINPUT_GAMEPAD_LED                          // Specifies a gamepad's LED color. For gamepads with a single color LED, the maximum of the RGB values will be used as the LED brightness.
{
    uint8_t    Red;                                             // The intensity of the red LED.
    uint8_t    Green;                                           // The intensity of the green LED.
    uint8_t    Blue;                                            // The intensity of the blue LED.
} XGAMEINPUT_GAMEPAD_LED, *PXGAMEINPUT_GAMEPAD_LED;

typedef struct _XGAMEINPUT_BATTERY_INFORMATION {                // Contains information on battery and charge state.
  XGAMEINPUT_BATTERY_STATE     State;                           // The current battery state.
  uint8_t                      Percent;                         // The percentage of battery life left, between 0 and 100. -1 signifies that it was impossible to determine a value or there is no battery.
} XGAMEINPUT_BATTERY_INFORMATION, *PXGAMEINPUT_BATTERY_INFORMATION;

typedef struct _XGAMEINPUT_CAPABILITIES                         // Describes the capabilities of a controller.
{
    XGAMEINPUT_GAMEPAD_TYPE     Type;
    uint16_t                    VendorId;                       // Identification number of the manufacturer or company behind the equipment.
    uint16_t                    ProductId;                      // Identification number defined by the manufacturer itself, it identifies a specific model or variant of its product.
    uint16_t                    ProductVersion;                 // Indicates the hardware or firmware revision of the device.
    uint16_t                    Flags;                          // Features of the controller.
    uint32_t                    nbrButtons;                     // How many supported buttons are available on the device.
    uint8_t                     nbrAxis;                        // How many supported axis are available on the device.
    uint8_t                     nbrTouchPads;                   // How many touchpads are available on the device.
} XGAMEINPUT_CAPABILITIES, *PXGAMEINPUT_CAPABILITIES;

typedef struct _XGAMEINPUT_TOUCHPAD_FINGER                      // Represents the current state of a finger on a touchpad.
{
    bool  Down;                                                 // True if the finger is down, false otherwise.
    float X;                                                    // X position, normalized 0 to 1, with the origin in the upper left.
    float Y;                                                    // Y position, normalized 0 to 1, with the origin in the upper left.
    float Pressure;                                             // Pressure value.
} XGAMEINPUT_TOUCHPAD_FINGER, *PXGAMEINPUT_TOUCHPAD_FINGER;

typedef struct _XGAMEINPUT_TOUCHPAD                             // Represents the current state of a touchpad.
{
    uint8_t                     FingerCount;                               // The count represents the number of successfully queried finger slots, not the number of fingers currently touching the pad. Each slot's `Down` field tells you whether that finger is touching it.
    XGAMEINPUT_TOUCHPAD_FINGER  Fingers[XGAMEINPUT_TOUCHPAD_MAX_FINGERS];  // Contains the current state of fingers of a touchpad.
} XGAMEINPUT_TOUCHPAD, *PXGAMEINPUT_TOUCHPAD;

typedef struct _XGAMEINPUT_MOTION_SENSORS                       // Represents the current accelerometer and gyroscope data of the sensors.
{
    float Accel[XGAMEINPUT_MOTION_SENSORS_AXIS];                // Accelerometer (X,Y,Z).
    float AccelRate;                                            // Accelerometer data rate (number of events per second).
    float AccelLeft[XGAMEINPUT_MOTION_SENSORS_AXIS];            // Accelerometer for left Joy-Con controller and Wii nunchuk (X,Y,Z).
    float AccelLeftRate;                                        // Accelerometer for left Joy-Con controller and Wii nunchuk data rate (number of events per second).
    float AccelRight[XGAMEINPUT_MOTION_SENSORS_AXIS];           // Accelerometer for right Joy-Con controller (X,Y,Z).
    float AccelRightRate;                                       // Accelerometer for right Joy-Con controller data rate (number of events per second).
    float Gyro[XGAMEINPUT_MOTION_SENSORS_AXIS];                 // Gyroscope (X,Y,Z).
    float GyroRate;                                             // Gyroscope data rate (number of events per second).
    float GyroLeft[XGAMEINPUT_MOTION_SENSORS_AXIS];             // Gyroscope for left Joy-Con controller (X,Y,Z).
    float GyroLeftRate;                                         // Gyroscope for left Joy-Con controller data rate (number of events per second).
    float GyroRight[XGAMEINPUT_MOTION_SENSORS_AXIS];            // Gyroscope for right Joy-Con controller (X,Y,Z).
    float GyroRightRate;                                        // Gyroscope for right Joy-Con controller data rate (number of events per second).
} XGAMEINPUT_MOTION_SENSORS, *PXGAMEINPUT_MOTION_SENSORS;

typedef struct _XGAMEINPUT_CAPSENSE                             // Represents the current state of the capacitive sensors.
{
    bool StickLeft;                                             // Activated by touching the top of the analog left stick.
    bool StickRight;                                            // Activated by touching the top of the analog right stick.
    bool GripLeft;                                              // Activated by gripping the left handle of the controller.
    bool GripRight;                                             // Activated by gripping the right handle of the controller.
} XGAMEINPUT_CAPSENSE, *PXGAMEINPUT_CAPSENSE;

// Dualsense (DS5)
typedef enum _XGAMEINPUT_TRIGGER_EFFECT {
  XGAMEINPUT_TRIGGER_EFFECT_BOTH = 0,
  XGAMEINPUT_TRIGGER_EFFECT_LEFT,
  XGAMEINPUT_TRIGGER_EFFECT_RIGHT,
} XGAMEINPUT_TRIGGER_EFFECT;

typedef enum _XGAMEINPUT_TRIGGER_EFFECT_MODE{                   // Offically recognized modes
  XGAMEINPUT_TRIGGER_EFFECT_MODE_OFF = 0,     
  XGAMEINPUT_TRIGGER_EFFECT_MODE_FEEDBACK,                      // Constant resistance from a zone to the end of the travel. The simplest "heavy trigger".
  XGAMEINPUT_TRIGGER_EFFECT_MODE_WEAPON,                        // Resistance between two zones that gives way with a click, like a real gun trigger.
  XGAMEINPUT_TRIGGER_EFFECT_MODE_VIBRATION                      // The trigger vibrates from a zone to the end of the travel.
} XGAMEINPUT_TRIGGER_EFFECT_MODE;

typedef struct _XGAMEINPUT_TRIGGER_EFFECT_PARAM {
  uint8_t position;	                                            // Zone (position)	[0~9]: The trigger travel split into 10 zones. 0 is released, 9 is fully pressed. 
  uint8_t strength;	                                            // Resistance force [0~8]: 1 is barely there, 8 is the strongest the motor can push. 0 is same as Off mode.
  uint8_t amplitude;                                            // Amplitude	[0~8]: Vibration intensity. 0 is same as Off mode.
  uint8_t frequency;                                            // Frequency	[0~255]: Vibration frequency in Hz. 0 is same as Off mode.
  uint8_t start;                                                // Position [2~7] where the stiffness of trigger start changing.
  uint8_t end;                                                  // Position [start+1~8] where the stiffness of trigger finish changing
} XGAMEINPUT_TRIGGER_EFFECT_PARAM;

// Common
// ------
typedef uint32_t(XGAMEINPUT_API* XGameInputGetState_t)(uint32_t PlayerIndex, XGAMEINPUT_GAMEPAD* pGamepad);
typedef uint32_t(XGAMEINPUT_API* XGameInputSetState_t)(uint32_t PlayerIndex, const XGAMEINPUT_VIBRATION* pVibration);
typedef uint32_t(XGAMEINPUT_API* XGameInputGetCapabilities_t)(uint32_t PlayerIndex, XGAMEINPUT_CAPABILITIES* pCapabilities);
typedef uint32_t(XGAMEINPUT_API* XGameInputGetBatteryInfo_t)(uint32_t PlayerIndex, XGAMEINPUT_BATTERY_INFORMATION *pBatteryInfo);
// Steam Input
// -----------
typedef uint32_t(XGAMEINPUT_API* XGameInputGetSteamHandle_t)(uint32_t PlayerIndex, uint64_t* pInputHandle);
// Hardware specific
// -----------------
typedef uint32_t(XGAMEINPUT_API* XGameInputSetLED_t)(uint32_t PlayerIndex, const XGAMEINPUT_GAMEPAD_LED* pRGB);
typedef uint32_t(XGAMEINPUT_API* XGameInputGetTouchpad_t)(uint32_t PlayerIndex, uint32_t TouchPadIndex, XGAMEINPUT_TOUCHPAD* pTouchPad);
typedef uint32_t(XGAMEINPUT_API* XGameInputGetMotionSensors_t)(uint32_t PlayerIndex, XGAMEINPUT_MOTION_SENSORS* pSensors);
typedef uint32_t(XGAMEINPUT_API* XGameInputGetCapSense_t)(uint32_t PlayerIndex, XGAMEINPUT_CAPSENSE* pCapSense);
typedef uint32_t(XGAMEINPUT_API* XGameInputSetTriggerEffect_t)(
    uint32_t PlayerIndex,
    XGAMEINPUT_TRIGGER_EFFECT trigger,
    XGAMEINPUT_TRIGGER_EFFECT_MODE mode,
    const XGAMEINPUT_TRIGGER_EFFECT_PARAM* pEffectParam);
typedef uint32_t(XGAMEINPUT_API* XGameInputDisconnect_t)(uint32_t PlayerIndex);
// Graceful shutdown (Linux or dynamic lib unloading)
// --------------------------------------------------
typedef uint32_t(XGAMEINPUT_API* XGameInputShutdown_t)();

#ifdef __cplusplus
extern "C" {
#endif
    // Common
    // ------
    uint32_t XGAMEINPUT_API XGameInputGetState(uint32_t PlayerIndex, XGAMEINPUT_GAMEPAD* pGamepad);                                           // Retrieves the current state of the specified controller.
    uint32_t XGAMEINPUT_API XGameInputSetState(uint32_t PlayerIndex, const XGAMEINPUT_VIBRATION* pVibration);                                 // Sends data to the specified controller. This function is used to activate vibration motors.
    uint32_t XGAMEINPUT_API XGameInputGetCapabilities(uint32_t PlayerIndex, XGAMEINPUT_CAPABILITIES* pCapabilities);                          // Retrieves the capabilities and features of the specified controller.
    uint32_t XGAMEINPUT_API XGameInputGetBatteryInfo(uint32_t PlayerIndex, XGAMEINPUT_BATTERY_INFORMATION *pBatteryInfo);                     // Retrieves information on battery and charge state of the specified controller.
    
    // Steam Input
    // -----------
    uint32_t XGAMEINPUT_API XGameInputGetSteamHandle(uint32_t PlayerIndex, uint64_t* pInputHandle);                                           // Returns an `InputHandle_t` for the specified controller that can be used with the Steam Input API.
    
    // Hardware specific
    // -----------------
    uint32_t XGAMEINPUT_API XGameInputSetLED(uint32_t PlayerIndex, const XGAMEINPUT_GAMEPAD_LED* pRGB);                                       // Update the specified controller's LED color.
    uint32_t XGAMEINPUT_API XGameInputGetTouchpad(uint32_t PlayerIndex, uint32_t TouchPadIndex, XGAMEINPUT_TOUCHPAD* pTouchPad);              // Retrieves the current state of the specified touchpad of the specified controller.
    uint32_t XGAMEINPUT_API XGameInputGetMotionSensors(uint32_t PlayerIndex, XGAMEINPUT_MOTION_SENSORS* pSensors);                            // Retrieves the current state of the motions sensors (accelerometer and gyroscope data) of the specified controller.
    uint32_t XGAMEINPUT_API XGameInputGetCapSense(uint32_t PlayerIndex, XGAMEINPUT_CAPSENSE* pCapSense);                                      // Retrieves the current state of the capacitive sensors of the specified controller.
    uint32_t XGAMEINPUT_API XGameInputSetTriggerEffect(
        uint32_t PlayerIndex,
        XGAMEINPUT_TRIGGER_EFFECT trigger,
        XGAMEINPUT_TRIGGER_EFFECT_MODE mode,
        const XGAMEINPUT_TRIGGER_EFFECT_PARAM* pEffectParam);                                                                                 // Send a trigger effect to the specified trigger on the specified controller (Dualsense only). 
                                                                                                                                              // pEffectParam can be null when mode is off.
    uint32_t XGAMEINPUT_API XGameInputDisconnect(uint32_t PlayerIndex);                                                                       // Send a disconnect request to the specified wireless controller
                                                                                                                                              // Currently only supports Dualshock 4 on Bluetooth or with the Sony DUALSHOCK 4 USB Wireless Adaptor. 
                                                                                                                                              
    // Graceful shutdown (Linux or dynamic lib unloading)
    // --------------------------------------------------
    uint32_t XGAMEINPUT_API XGameInputShutdown();                                                                                             // Shutdown and clean up XGameInput event loop and associated subsystems.
                                                                                                                                              // Call this before dynamically unloading the library or when running on Linux.
                                                                                                                                              // On Windows, this is handled automatically when `ExitProcess()` is called.                                                                                                              
                                                                                                                                
#ifdef __cplusplus
}
#endif