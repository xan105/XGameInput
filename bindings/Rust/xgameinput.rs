//!
//! These bindings were machine-generated.
//! I'll replace them with proper ones later.
//! This should be enough to get things going for now.
//!
//! Rust bindings for the C-compatible XGameInput.dll API.

#![cfg(windows)]
#![allow(non_snake_case)]

use core::ffi::{c_char, c_void};
use core::mem::transmute_copy;
use core::ptr;

pub const SUCCESS: u32 = 0;
pub const ERROR_BAD_ARGUMENTS: u32 = 160;
pub const ERROR_DEVICE_NOT_CONNECTED: u32 = 1167;

pub const PLAYER_MAX: u32 = 8;
pub const TOUCHPAD_MAX_FINGERS: usize = 5;
pub const MOTION_SENSORS_AXIS: usize = 3;
pub const GAMEPAD_STICK_DEADZONE: f32 = 0.05;
pub const GAMEPAD_TRIGGER_THRESHOLD: f32 = 0.12;

pub const BUTTON_SOUTH: u32 = 1 << 0;
pub const BUTTON_EAST: u32 = 1 << 1;
pub const BUTTON_WEST: u32 = 1 << 2;
pub const BUTTON_NORTH: u32 = 1 << 3;
pub const BUTTON_SELECT: u32 = 1 << 4;
pub const BUTTON_GUIDE: u32 = 1 << 5;
pub const BUTTON_START: u32 = 1 << 6;
pub const BUTTON_LEFT_STICK: u32 = 1 << 7;
pub const BUTTON_RIGHT_STICK: u32 = 1 << 8;
pub const BUTTON_LEFT_SHOULDER: u32 = 1 << 9;
pub const BUTTON_RIGHT_SHOULDER: u32 = 1 << 10;
pub const BUTTON_DPAD_UP: u32 = 1 << 11;
pub const BUTTON_DPAD_DOWN: u32 = 1 << 12;
pub const BUTTON_DPAD_LEFT: u32 = 1 << 13;
pub const BUTTON_DPAD_RIGHT: u32 = 1 << 14;
pub const BUTTON_RIGHT_PADDLE1: u32 = 1 << 15;
pub const BUTTON_LEFT_PADDLE1: u32 = 1 << 16;
pub const BUTTON_RIGHT_PADDLE2: u32 = 1 << 17;
pub const BUTTON_LEFT_PADDLE2: u32 = 1 << 18;
pub const BUTTON_TOUCHPAD: u32 = 1 << 19;
pub const BUTTON_MISC1: u32 = 1 << 20;
pub const BUTTON_MISC2: u32 = 1 << 21;
pub const BUTTON_MISC3: u32 = 1 << 22;
pub const BUTTON_MISC4: u32 = 1 << 23;
pub const BUTTON_MISC5: u32 = 1 << 24;
pub const BUTTON_MISC6: u32 = 1 << 25;

pub const IS_WIRELESS: u32 = 1 << 0;
pub const HAS_RUMBLE: u32 = 1 << 1;
pub const HAS_TRIGGER_RUMBLE: u32 = 1 << 2;
pub const HAS_LED: u32 = 1 << 3;
pub const HAS_PLAYER_LED: u32 = 1 << 4;
pub const HAS_TOUCHPAD: u32 = 1 << 5;
pub const HAS_ACCEL: u32 = 1 << 6;
pub const HAS_GYRO: u32 = 1 << 7;
pub const HAS_CAPSENSE_STICK: u32 = 1 << 8;
pub const HAS_CAPSENSE_GRIP: u32 = 1 << 9;

#[repr(u32)]
#[derive(Clone, Copy, Debug, Default, PartialEq, Eq)]
pub enum GamepadType {
    #[default] Unknown = 0,
    Xbox360, XboxOne, Ps3, Ps4, Ps5, SwitchPro, Steam, Wii,
}

#[repr(u32)]
#[derive(Clone, Copy, Debug, Default, PartialEq, Eq)]
pub enum BatteryState {
    #[default] Unknown = 0,
    Charged, Charging, Discharging,
}

#[repr(C)]
#[derive(Clone, Copy, Debug, Default)]
pub struct Gamepad {
    pub Buttons: u32,
    pub TriggerLeft: f32,
    pub TriggerRight: f32,
    pub StickLeftX: f32,
    pub StickLeftY: f32,
    pub StickRightX: f32,
    pub StickRightY: f32,
}

#[repr(C)]
#[derive(Clone, Copy, Debug, Default)]
pub struct Vibration {
    pub LeftMotorSpeed: f32,
    pub RightMotorSpeed: f32,
    pub LeftTriggerSpeed: f32,
    pub RightTriggerSpeed: f32,
    pub Duration: u32,
}

#[repr(C)]
#[derive(Clone, Copy, Debug, Default)]
pub struct GamepadLed {
    pub Red: u8,
    pub Green: u8,
    pub Blue: u8,
}

#[repr(C)]
#[derive(Clone, Copy, Debug, Default)]
pub struct BatteryInformation {
    pub State: BatteryState,
    /// The C header documents -1 as unavailable; preserve its raw byte as 255.
    pub Percent: u8,
}

#[repr(C)]
#[derive(Clone, Copy, Debug, Default)]
pub struct Capabilities {
    pub Type: GamepadType,
    pub VendorId: u16,
    pub ProductId: u16,
    pub ProductVersion: u16,
    pub Flags: u16,
    pub nbrButtons: u32,
    pub nbrAxis: u8,
    pub nbrTouchPads: u8,
}

#[repr(C)]
#[derive(Clone, Copy, Debug, Default)]
pub struct TouchpadFinger {
    pub Down: u8, // C bool: one byte
    pub X: f32,
    pub Y: f32,
    pub Pressure: f32,
}

#[repr(C)]
#[derive(Clone, Copy, Debug)]
pub struct Touchpad {
    pub FingerCount: u8,
    pub Fingers: [TouchpadFinger; TOUCHPAD_MAX_FINGERS],
}
impl Default for Touchpad {
    fn default() -> Self { Self { FingerCount: 0, Fingers: [TouchpadFinger::default(); TOUCHPAD_MAX_FINGERS] } }
}

#[repr(C)]
#[derive(Clone, Copy, Debug, Default)]
pub struct MotionSensors {
    pub Accel: [f32; MOTION_SENSORS_AXIS],
    pub AccelRate: f32,
    pub AccelLeft: [f32; MOTION_SENSORS_AXIS],
    pub AccelLeftRate: f32,
    pub AccelRight: [f32; MOTION_SENSORS_AXIS],
    pub AccelRightRate: f32,
    pub Gyro: [f32; MOTION_SENSORS_AXIS],
    pub GyroRate: f32,
    pub GyroLeft: [f32; MOTION_SENSORS_AXIS],
    pub GyroLeftRate: f32,
    pub GyroRight: [f32; MOTION_SENSORS_AXIS],
    pub GyroRightRate: f32,
}

#[repr(C)]
#[derive(Clone, Copy, Debug, Default)]
pub struct CapSense {
    pub StickLeft: u8,
    pub StickRight: u8,
    pub GripLeft: u8,
    pub GripRight: u8,
}

#[repr(u32)]
#[derive(Clone, Copy, Debug, Default, PartialEq, Eq)]
pub enum TriggerEffect {
    #[default] Both = 0, Left, Right,
}
#[repr(u32)]
#[derive(Clone, Copy, Debug, Default, PartialEq, Eq)]
pub enum TriggerEffectMode {
    #[default] Off = 0, Feedback, Weapon, Vibration,
}
#[repr(C)]
#[derive(Clone, Copy, Debug, Default)]
pub struct TriggerEffectParam {
    pub position: u8,
    pub strength: u8,
    pub amplitude: u8,
    pub frequency: u8,
    pub start: u8,
    pub end: u8,
}

type GetStateFn = unsafe extern "system" fn(u32, *mut Gamepad) -> u32;
type SetStateFn = unsafe extern "system" fn(u32, *const Vibration) -> u32;
type GetCapabilitiesFn = unsafe extern "system" fn(u32, *mut Capabilities) -> u32;
type GetBatteryInfoFn = unsafe extern "system" fn(u32, *mut BatteryInformation) -> u32;
type GetSteamHandleFn = unsafe extern "system" fn(u32, *mut u64) -> u32;
type SetLedFn = unsafe extern "system" fn(u32, *const GamepadLed) -> u32;
type GetTouchpadFn = unsafe extern "system" fn(u32, u32, *mut Touchpad) -> u32;
type GetMotionSensorsFn = unsafe extern "system" fn(u32, *mut MotionSensors) -> u32;
type GetCapSenseFn = unsafe extern "system" fn(u32, *mut CapSense) -> u32;
type SetTriggerEffectFn = unsafe extern "system" fn(u32, TriggerEffect, TriggerEffectMode, *const TriggerEffectParam) -> u32;
type TurnOffFn = unsafe extern "system" fn(u32) -> u32;
type ShutdownFn = unsafe extern "system" fn() -> u32;

#[link(name = "kernel32")]
extern "system" {
    fn LoadLibraryW(name: *const u16) -> *mut c_void;
    fn GetProcAddress(module: *mut c_void, name: *const c_char) -> *mut c_void;
    fn FreeLibrary(module: *mut c_void) -> i32;
}

#[derive(Debug)]
pub enum Error {
    LoadLibraryFailed,
    MissingSymbol(&'static str),
}
impl core::fmt::Display for Error {
    fn fmt(&self, f: &mut core::fmt::Formatter<'_>) -> core::fmt::Result {
        match self {
            Self::LoadLibraryFailed => write!(f, "LoadLibraryW failed"),
            Self::MissingSymbol(s) => write!(f, "XGameInput DLL is missing export {s}"),
        }
    }
}
impl std::error::Error for Error {}

unsafe fn resolve<T: Copy>(module: *mut c_void, name: &'static [u8], label: &'static str) -> Result<T, Error> {
    let p = GetProcAddress(module, name.as_ptr().cast());
    if p.is_null() { return Err(Error::MissingSymbol(label)); }
    Ok(transmute_copy(&p))
}

pub struct XGameInput {
    module: *mut c_void,
    get_state: GetStateFn,
    set_state: SetStateFn,
    get_capabilities: GetCapabilitiesFn,
    get_battery_info: GetBatteryInfoFn,
    get_steam_handle: GetSteamHandleFn,
    set_led: SetLedFn,
    get_touchpad: GetTouchpadFn,
    get_motion_sensors: GetMotionSensorsFn,
    get_cap_sense: GetCapSenseFn,
    set_trigger_effect: SetTriggerEffectFn,
    turn_off: TurnOffFn,
    shutdown: ShutdownFn,
}
impl XGameInput {
    /// Load the DLL and resolve every export declared by XGameInput.h.
    pub fn open(path: &str) -> Result<Self, Error> {
        let wide: Vec<u16> = path.encode_utf16().chain(core::iter::once(0)).collect();
        unsafe {
            let module = LoadLibraryW(wide.as_ptr());
            if module.is_null() { return Err(Error::LoadLibraryFailed); }
            let loaded = (|| Ok(Self {
                module,
                get_state: resolve(module, b"XGameInputGetState\0", "XGameInputGetState")?,
                set_state: resolve(module, b"XGameInputSetState\0", "XGameInputSetState")?,
                get_capabilities: resolve(module, b"XGameInputGetCapabilities\0", "XGameInputGetCapabilities")?,
                get_battery_info: resolve(module, b"XGameInputGetBatteryInfo\0", "XGameInputGetBatteryInfo")?,
                get_steam_handle: resolve(module, b"XGameInputGetSteamHandle\0", "XGameInputGetSteamHandle")?,
                set_led: resolve(module, b"XGameInputSetLED\0", "XGameInputSetLED")?,
                get_touchpad: resolve(module, b"XGameInputGetTouchpad\0", "XGameInputGetTouchpad")?,
                get_motion_sensors: resolve(module, b"XGameInputGetMotionSensors\0", "XGameInputGetMotionSensors")?,
                get_cap_sense: resolve(module, b"XGameInputGetCapSense\0", "XGameInputGetCapSense")?,
                set_trigger_effect: resolve(module, b"XGameInputSetTriggerEffect\0", "XGameInputSetTriggerEffect")?,
                turn_off: resolve(module, b"XGameInputTurnOff\0", "XGameInputTurnOff")?,
                shutdown: resolve(module, b"XGameInputShutdown\0", "XGameInputShutdown")?,
            }));
            if loaded.is_err() { FreeLibrary(module); }
            loaded
        }
    }

    pub fn get_state(&self, player: u32, out: &mut Gamepad) -> u32 { unsafe { (self.get_state)(player, out) } }
    pub fn set_state(&self, player: u32, value: &Vibration) -> u32 { unsafe { (self.set_state)(player, value) } }
    pub fn get_capabilities(&self, player: u32, out: &mut Capabilities) -> u32 { unsafe { (self.get_capabilities)(player, out) } }
    pub fn get_battery_info(&self, player: u32, out: &mut BatteryInformation) -> u32 { unsafe { (self.get_battery_info)(player, out) } }
    pub fn get_steam_handle(&self, player: u32, out: &mut u64) -> u32 { unsafe { (self.get_steam_handle)(player, out) } }
    pub fn set_led(&self, player: u32, rgb: &GamepadLed) -> u32 { unsafe { (self.set_led)(player, rgb) } }
    pub fn get_touchpad(&self, player: u32, index: u32, out: &mut Touchpad) -> u32 { unsafe { (self.get_touchpad)(player, index, out) } }
    pub fn get_motion_sensors(&self, player: u32, out: &mut MotionSensors) -> u32 { unsafe { (self.get_motion_sensors)(player, out) } }
    pub fn get_cap_sense(&self, player: u32, out: &mut CapSense) -> u32 { unsafe { (self.get_cap_sense)(player, out) } }
    pub fn set_trigger_effect(&self, player: u32, trigger: TriggerEffect, mode: TriggerEffectMode, param: Option<&TriggerEffectParam>) -> u32 {
        unsafe { (self.set_trigger_effect)(player, trigger, mode, param.map_or(ptr::null(), |p| p)) }
    }
    pub fn turn_off(&self, player: u32) -> u32 { unsafe { (self.turn_off)(player) } }
    pub fn shutdown(&self) -> u32 { unsafe { (self.shutdown)() } }
}
impl Drop for XGameInput {
    fn drop(&mut self) { unsafe { if !self.module.is_null() { FreeLibrary(self.module); self.module = ptr::null_mut(); } } }
}

// C header's bool fields are one byte. These helpers convert the raw ABI values.
impl TouchpadFinger { pub fn is_down(&self) -> bool { self.Down != 0 } }
impl CapSense {
    pub fn stick_left(&self) -> bool { self.StickLeft != 0 }
    pub fn stick_right(&self) -> bool { self.StickRight != 0 }
    pub fn grip_left(&self) -> bool { self.GripLeft != 0 }
    pub fn grip_right(&self) -> bool { self.GripRight != 0 }
}
