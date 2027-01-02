// Windows-only XGameInput bindings. Generated from XGameInput.h.
// Uses core:dynlib (LoadLibraryW/GetProcAddress/FreeLibrary on Windows).
// These bindings were machine-generated.
// I'll replace them with proper ones later.
// This should be enough to get things going for now.
package xgameinput

import "core:dynlib"

SUCCESS                  :: u32(0)
ERROR_BAD_ARGUMENTS      :: u32(160)
ERROR_DEVICE_NOT_CONNECTED :: u32(1167)

PLAYER_MAX               :: u32(8)
TOUCHPAD_MAX_FINGERS     :: 5
MOTION_SENSORS_AXIS      :: 3
GAMEPAD_STICK_DEADZONE   :: f32(0.05)
GAMEPAD_TRIGGER_THRESHOLD :: f32(0.12)

BUTTON_SOUTH          :: u32(1 << 0)
BUTTON_EAST           :: u32(1 << 1)
BUTTON_WEST           :: u32(1 << 2)
BUTTON_NORTH          :: u32(1 << 3)
BUTTON_SELECT         :: u32(1 << 4)
BUTTON_GUIDE          :: u32(1 << 5)
BUTTON_START          :: u32(1 << 6)
BUTTON_LEFT_STICK     :: u32(1 << 7)
BUTTON_RIGHT_STICK    :: u32(1 << 8)
BUTTON_LEFT_SHOULDER  :: u32(1 << 9)
BUTTON_RIGHT_SHOULDER :: u32(1 << 10)
BUTTON_DPAD_UP        :: u32(1 << 11)
BUTTON_DPAD_DOWN      :: u32(1 << 12)
BUTTON_DPAD_LEFT      :: u32(1 << 13)
BUTTON_DPAD_RIGHT     :: u32(1 << 14)
BUTTON_RIGHT_PADDLE1  :: u32(1 << 15)
BUTTON_LEFT_PADDLE1   :: u32(1 << 16)
BUTTON_RIGHT_PADDLE2  :: u32(1 << 17)
BUTTON_LEFT_PADDLE2   :: u32(1 << 18)
BUTTON_TOUCHPAD       :: u32(1 << 19)
BUTTON_MISC1          :: u32(1 << 20)
BUTTON_MISC2          :: u32(1 << 21)
BUTTON_MISC3          :: u32(1 << 22)
BUTTON_MISC4          :: u32(1 << 23)
BUTTON_MISC5          :: u32(1 << 24)
BUTTON_MISC6          :: u32(1 << 25)

IS_WIRELESS       :: u32(1 << 0)
HAS_RUMBLE        :: u32(1 << 1)
HAS_TRIGGER_RUMBLE :: u32(1 << 2)
HAS_LED           :: u32(1 << 3)
HAS_PLAYER_LED    :: u32(1 << 4)
HAS_TOUCHPAD      :: u32(1 << 5)
HAS_ACCEL         :: u32(1 << 6)
HAS_GYRO          :: u32(1 << 7)
HAS_CAPSENSE_STICK :: u32(1 << 8)
HAS_CAPSENSE_GRIP  :: u32(1 << 9)

Gamepad_Type :: enum i32 {
    UNKNOWN = 0,
    XBOX360,
    XBOXONE,
    PS3,
    PS4,
    PS5,
    SWITCH_PRO,
    STEAM,
    WII,
}
Battery_State :: enum i32 {
    UNKNOWN = 0,
    CHARGED,
    CHARGING,
    DISCHARGING,
}
Trigger_Effect :: enum i32 {
    BOTH = 0,
    LEFT,
    RIGHT,
}
Trigger_Effect_Mode :: enum i32 {
    OFF = 0,
    FEEDBACK,
    WEAPON,
    VIBRATION,
}

Gamepad :: struct {
    Buttons:      u32,
    TriggerLeft:  f32,
    TriggerRight: f32,
    StickLeftX:   f32,
    StickLeftY:   f32,
    StickRightX:  f32,
    StickRightY:  f32,
}
Vibration :: struct {
    LeftMotorSpeed:    f32,
    RightMotorSpeed:   f32,
    LeftTriggerSpeed:  f32,
    RightTriggerSpeed: f32,
    Duration:          u32,
}
Gamepad_LED :: struct {
    Red, Green, Blue: u8,
}
Battery_Information :: struct {
    State:   Battery_State,
    Percent: u8, // C header uses a byte; 255 represents its documented -1/unavailable value.
}
Capabilities :: struct {
    Type:          Gamepad_Type,
    VendorId:      u16,
    ProductId:     u16,
    ProductVersion:u16,
    Flags:         u16,
    nbrButtons:    u32,
    nbrAxis:       u8,
    nbrTouchPads:  u8,
}
Touchpad_Finger :: struct {
    Down:     bool,
    X:        f32,
    Y:        f32,
    Pressure: f32,
}
Touchpad :: struct {
    FingerCount: u8,
    Fingers: [TOUCHPAD_MAX_FINGERS]Touchpad_Finger,
}
Motion_Sensors :: struct {
    Accel:          [MOTION_SENSORS_AXIS]f32,
    AccelRate:      f32,
    AccelLeft:      [MOTION_SENSORS_AXIS]f32,
    AccelLeftRate:  f32,
    AccelRight:     [MOTION_SENSORS_AXIS]f32,
    AccelRightRate: f32,
    Gyro:           [MOTION_SENSORS_AXIS]f32,
    GyroRate:       f32,
    GyroLeft:       [MOTION_SENSORS_AXIS]f32,
    GyroLeftRate:   f32,
    GyroRight:      [MOTION_SENSORS_AXIS]f32,
    GyroRightRate:  f32,
}
CapSense :: struct {
    StickLeft:  bool,
    StickRight: bool,
    GripLeft:   bool,
    GripRight:  bool,
}
Trigger_Effect_Param :: struct {
    position:  u8,
    strength:  u8,
    amplitude: u8,
    frequency: u8,
    start:     u8,
    end:       u8,
}

// C function pointers use __stdcall on Windows, represented by Odin's "system" convention.
Get_State_Proc :: proc "system" (player: u32, gamepad: ^Gamepad) -> u32
Set_State_Proc :: proc "system" (player: u32, vibration: ^Vibration) -> u32
Get_Capabilities_Proc :: proc "system" (player: u32, caps: ^Capabilities) -> u32
Get_Battery_Info_Proc :: proc "system" (player: u32, info: ^Battery_Information) -> u32
Get_Steam_Handle_Proc :: proc "system" (player: u32, handle: ^u64) -> u32
Set_LED_Proc :: proc "system" (player: u32, rgb: ^Gamepad_LED) -> u32
Get_Touchpad_Proc :: proc "system" (player, touchpad_index: u32, pad: ^Touchpad) -> u32
Get_Motion_Sensors_Proc :: proc "system" (player: u32, sensors: ^Motion_Sensors) -> u32
Get_Cap_Sense_Proc :: proc "system" (player: u32, capsense: ^CapSense) -> u32
Set_Trigger_Effect_Proc :: proc "system" (player: u32, trigger: Trigger_Effect, mode: Trigger_Effect_Mode, param: ^Trigger_Effect_Param) -> u32
Turn_Off_Proc :: proc "system" (player: u32) -> u32
Shutdown_Proc :: proc "system" () -> u32

XGameInput :: struct {
    library: dynlib.Library,
    get_state: Get_State_Proc,
    set_state: Set_State_Proc,
    get_capabilities: Get_Capabilities_Proc,
    get_battery_info: Get_Battery_Info_Proc,
    get_steam_handle: Get_Steam_Handle_Proc,
    set_led: Set_LED_Proc,
    get_touchpad: Get_Touchpad_Proc,
    get_motion_sensors: Get_Motion_Sensors_Proc,
    get_cap_sense: Get_Cap_Sense_Proc,
    set_trigger_effect: Set_Trigger_Effect_Proc,
    turn_off: Turn_Off_Proc,
    shutdown: Shutdown_Proc,
}

load_proc :: proc(library: dynlib.Library, name: string) -> rawptr {
    ptr, ok := dynlib.symbol_address(library, name)
    if !ok do return nil
    return ptr
}

open :: proc(path: string) -> (api: XGameInput, ok: bool) {
    lib, loaded := dynlib.load_library(path)
    if !loaded do return

    api.library = lib

    p := load_proc(lib, "XGameInputGetState")
    if p == nil do goto fail
    api.get_state = transmute(Get_State_Proc)p

    p = load_proc(lib, "XGameInputSetState")
    if p == nil do goto fail
    api.set_state = transmute(Set_State_Proc)p

    p = load_proc(lib, "XGameInputGetCapabilities")
    if p == nil do goto fail
    api.get_capabilities = transmute(Get_Capabilities_Proc)p

    p = load_proc(lib, "XGameInputGetBatteryInfo")
    if p == nil do goto fail
    api.get_battery_info = transmute(Get_Battery_Info_Proc)p

    p = load_proc(lib, "XGameInputGetSteamHandle")
    if p == nil do goto fail
    api.get_steam_handle = transmute(Get_Steam_Handle_Proc)p

    p = load_proc(lib, "XGameInputSetLED")
    if p == nil do goto fail
    api.set_led = transmute(Set_LED_Proc)p

    p = load_proc(lib, "XGameInputGetTouchpad")
    if p == nil do goto fail
    api.get_touchpad = transmute(Get_Touchpad_Proc)p

    p = load_proc(lib, "XGameInputGetMotionSensors")
    if p == nil do goto fail
    api.get_motion_sensors = transmute(Get_Motion_Sensors_Proc)p

    p = load_proc(lib, "XGameInputGetCapSense")
    if p == nil do goto fail
    api.get_cap_sense = transmute(Get_Cap_Sense_Proc)p

    p = load_proc(lib, "XGameInputSetTriggerEffect")
    if p == nil do goto fail
    api.set_trigger_effect = transmute(Set_Trigger_Effect_Proc)p

    p = load_proc(lib, "XGameInputTurnOff")
    if p == nil do goto fail
    api.turn_off = transmute(Turn_Off_Proc)p

    p = load_proc(lib, "XGameInputShutdown")
    if p == nil do goto fail
    api.shutdown = transmute(Shutdown_Proc)p

    return api, true

fail:
    _ = dynlib.unload_library(lib)
    return {}, false
}

close :: proc(api: ^XGameInput) -> bool {
    if api == nil do return false
    ok := dynlib.unload_library(api.library)
    api^ = {}
    return ok
}

// Thin wrappers preserve the native status-code return convention.
get_state :: proc(api: ^XGameInput, player: u32, out: ^Gamepad) -> u32 {
    return api.get_state(player, out)
}
set_state :: proc(api: ^XGameInput, player: u32, value: ^Vibration) -> u32 {
    return api.set_state(player, value)
}
get_capabilities :: proc(api: ^XGameInput, player: u32, out: ^Capabilities) -> u32 {
    return api.get_capabilities(player, out)
}
get_battery_info :: proc(api: ^XGameInput, player: u32, out: ^Battery_Information) -> u32 {
    return api.get_battery_info(player, out)
}
get_steam_handle :: proc(api: ^XGameInput, player: u32, out: ^u64) -> u32 {
    return api.get_steam_handle(player, out)
}
set_led :: proc(api: ^XGameInput, player: u32, rgb: ^Gamepad_LED) -> u32 {
    return api.set_led(player, rgb)
}
get_touchpad :: proc(api: ^XGameInput, player, index: u32, out: ^Touchpad) -> u32 {
    return api.get_touchpad(player, index, out)
}
get_motion_sensors :: proc(api: ^XGameInput, player: u32, out: ^Motion_Sensors) -> u32 {
    return api.get_motion_sensors(player, out)
}
get_cap_sense :: proc(api: ^XGameInput, player: u32, out: ^CapSense) -> u32 {
    return api.get_cap_sense(player, out)
}
set_trigger_effect :: proc(api: ^XGameInput, player: u32, trigger: Trigger_Effect, mode: Trigger_Effect_Mode, param: ^Trigger_Effect_Param) -> u32 {
    return api.set_trigger_effect(player, trigger, mode, param)
}
turn_off :: proc(api: ^XGameInput, player: u32) -> u32 {
    return api.turn_off(player)
}
shutdown :: proc(api: ^XGameInput) -> u32 {
    return api.shutdown()
}
