//go:build windows

// These bindings were machine-generated.
// I'll replace them with proper ones later.
// This should be enough to get things going for now.

// Package xgameinput provides pure-Go bindings for XGameInput.dll.
package xgameinput

import (
	"fmt"
	"runtime"
	"unsafe"
	"golang.org/x/sys/windows"
)

const (
	// Result codes returned directly by XGameInput.dll.
	Success                 uint32 = 0
	ErrorBadArguments       uint32 = 160
	ErrorDeviceNotConnected uint32 = 1167

	PlayerMax                       = 8
	TouchpadMaxFingers              = 5
	MotionSensorsAxis               = 3
	GamepadStickDeadzone    float32 = 0.05
	GamepadTriggerThreshold float32 = 0.12
)

const (
	ButtonSouth uint32 = 1 << iota
	ButtonEast
	ButtonWest
	ButtonNorth
	ButtonSelect
	ButtonGuide
	ButtonStart
	ButtonLeftStick
	ButtonRightStick
	ButtonLeftShoulder
	ButtonRightShoulder
	ButtonDPadUp
	ButtonDPadDown
	ButtonDPadLeft
	ButtonDPadRight
	ButtonRightPaddle1
	ButtonLeftPaddle1
	ButtonRightPaddle2
	ButtonLeftPaddle2
	ButtonTouchpad
	ButtonMisc1
	ButtonMisc2
	ButtonMisc3
	ButtonMisc4
	ButtonMisc5
	ButtonMisc6
)

const (
	IsWireless uint16 = 1 << iota
	HasRumble
	HasTriggerRumble
	HasLED
	HasPlayerLED
	HasTouchpad
	HasAccel
	HasGyro
	HasCapsenseStick
	HasCapsenseGrip
)

type GamepadType int32
const (
	GamepadTypeUnknown GamepadType = iota
	GamepadTypeXbox360
	GamepadTypeXboxOne
	GamepadTypePS3
	GamepadTypePS4
	GamepadTypePS5
	GamepadTypeSwitchPro
	GamepadTypeSteam
	GamepadTypeWii
)

type BatteryState int32
const (
	BatteryStateUnknown BatteryState = iota
	BatteryStateCharged
	BatteryStateCharging
	BatteryStateDischarging
)

type TriggerEffect int32
const (
	TriggerEffectBoth TriggerEffect = iota
	TriggerEffectLeft
	TriggerEffectRight
)

type TriggerEffectMode int32
const (
	TriggerEffectModeOff TriggerEffectMode = iota
	TriggerEffectModeFeedback
	TriggerEffectModeWeapon
	TriggerEffectModeVibration
)

type Gamepad struct {
	Buttons      uint32
	TriggerLeft  float32
	TriggerRight float32
	StickLeftX   float32
	StickLeftY   float32
	StickRightX  float32
	StickRightY  float32
}

type Vibration struct {
	LeftMotorSpeed    float32
	RightMotorSpeed   float32
	LeftTriggerSpeed  float32
	RightTriggerSpeed float32
	Duration          uint32
}

type GamepadLED struct {
	Red   uint8
	Green uint8
	Blue  uint8
}

type BatteryInformation struct {
	State   BatteryState
	Percent uint8 // 255 means unavailable/no battery, as in the C uint8_t field.
}

type Capabilities struct {
	Type           GamepadType
	VendorID       uint16
	ProductID      uint16
	ProductVersion uint16
	Flags          uint16
	NbrButtons     uint32
	NbrAxis        uint8
	NbrTouchPads   uint8
}

type TouchpadFinger struct {
	Down     bool // C bool: one byte on Windows.
	X        float32
	Y        float32
	Pressure float32
}

type Touchpad struct {
	FingerCount uint8
	Fingers     [TouchpadMaxFingers]TouchpadFinger
}

type MotionSensors struct {
	Accel          [MotionSensorsAxis]float32
	AccelRate      float32
	AccelLeft      [MotionSensorsAxis]float32
	AccelLeftRate  float32
	AccelRight     [MotionSensorsAxis]float32
	AccelRightRate float32
	Gyro           [MotionSensorsAxis]float32
	GyroRate       float32
	GyroLeft       [MotionSensorsAxis]float32
	GyroLeftRate   float32
	GyroRight      [MotionSensorsAxis]float32
	GyroRightRate  float32
}

type Capsense struct {
	StickLeft  bool
	StickRight bool
	GripLeft   bool
	GripRight  bool
}

type TriggerEffectParam struct {
	Position  uint8
	Strength  uint8
	Amplitude uint8
	Frequency uint8
	Start     uint8
	End       uint8
}

type Library struct {
	dll                                                   *windows.LazyDLL
	getState, setState, getCapabilities, getBatteryInfo   *windows.LazyProc
	getSteamHandle, setLED, getTouchpad, getMotionSensors *windows.LazyProc
	getCapSense, setTriggerEffect, turnOff, shutdown      *windows.LazyProc
}

func Load() (*Library, error) {
	dll := windows.NewLazyDLL("XGameInput.dll")
	if err := dll.Load(); err != nil {
		return nil, fmt.Errorf("load XGameInput.dll: %w", err)
	}
	l := &Library{dll: dll}
	procs := []struct {
		name string
		dst  **windows.LazyProc
	}{
		{"XGameInputGetState", &l.getState},
		{"XGameInputSetState", &l.setState},
		{"XGameInputGetCapabilities", &l.getCapabilities},
		{"XGameInputGetBatteryInfo", &l.getBatteryInfo},
		{"XGameInputGetSteamHandle", &l.getSteamHandle},
		{"XGameInputSetLED", &l.setLED},
		{"XGameInputGetTouchpad", &l.getTouchpad},
		{"XGameInputGetMotionSensors", &l.getMotionSensors},
		{"XGameInputGetCapSense", &l.getCapSense},
		{"XGameInputSetTriggerEffect", &l.setTriggerEffect},
		{"XGameInputTurnOff", &l.turnOff},
		{"XGameInputShutdown", &l.shutdown},
	}
	for _, p := range procs {
		proc := dll.NewProc(p.name)
		if err := proc.Find(); err != nil {
			return nil, fmt.Errorf("resolve %s: %w", p.name, err)
		}
		*p.dst = proc
	}
	return l, nil
}

// Close releases the loaded DLL. Call this only after no other goroutine is
// using the Library. Call Shutdown first if the library requires explicit cleanup.
func (l *Library) Close() error {
	if l == nil || l.dll == nil {
		return nil
	}
	err := l.dll.Release()
	l.dll = nil
	return err
}

func (l *Library) call(p *windows.Proc, a ...uintptr) uint32 {
	r, _, _ := p.Call(a...)
	return uint32(r)
}
func ptr(p unsafe.Pointer) uintptr { return uintptr(p) }

func (l *Library) GetState(player uint32, out *Gamepad) uint32 {
	r := l.call(l.getState, uintptr(player), ptr(unsafe.Pointer(out)))
	runtime.KeepAlive(out)
	return r
}
func (l *Library) SetState(player uint32, vibration *Vibration) uint32 {
	r := l.call(l.setState, uintptr(player), ptr(unsafe.Pointer(vibration)))
	runtime.KeepAlive(vibration)
	return r
}
func (l *Library) GetCapabilities(player uint32, out *Capabilities) uint32 {
	r := l.call(l.getCapabilities, uintptr(player), ptr(unsafe.Pointer(out)))
	runtime.KeepAlive(out)
	return r
}
func (l *Library) GetBatteryInfo(player uint32, out *BatteryInformation) uint32 {
	r := l.call(l.getBatteryInfo, uintptr(player), ptr(unsafe.Pointer(out)))
	runtime.KeepAlive(out)
	return r
}
func (l *Library) GetSteamHandle(player uint32, out *uint64) uint32 {
	r := l.call(l.getSteamHandle, uintptr(player), ptr(unsafe.Pointer(out)))
	runtime.KeepAlive(out)
	return r
}
func (l *Library) SetLED(player uint32, rgb *GamepadLED) uint32 {
	r := l.call(l.setLED, uintptr(player), ptr(unsafe.Pointer(rgb)))
	runtime.KeepAlive(rgb)
	return r
}
func (l *Library) GetTouchpad(player, touchpadIndex uint32, out *Touchpad) uint32 {
	r := l.call(l.getTouchpad, uintptr(player), uintptr(touchpadIndex), ptr(unsafe.Pointer(out)))
	runtime.KeepAlive(out)
	return r
}
func (l *Library) GetMotionSensors(player uint32, out *MotionSensors) uint32 {
	r := l.call(l.getMotionSensors, uintptr(player), ptr(unsafe.Pointer(out)))
	runtime.KeepAlive(out)
	return r
}
func (l *Library) GetCapSense(player uint32, out *Capsense) uint32 {
	r := l.call(l.getCapSense, uintptr(player), ptr(unsafe.Pointer(out)))
	runtime.KeepAlive(out)
	return r
}
// A nil param is passed as NULL, as permitted by the header when mode is off.
func (l *Library) SetTriggerEffect(player uint32, trigger TriggerEffect, mode TriggerEffectMode, param *TriggerEffectParam) uint32 {
	r := l.call(l.setTriggerEffect, uintptr(player), uintptr(trigger), uintptr(mode), ptr(unsafe.Pointer(param)))
	runtime.KeepAlive(param)
	return r
}
func (l *Library) TurnOff(player uint32) uint32 {
	return l.call(l.turnOff, uintptr(player))
}
func (l *Library) Shutdown() uint32 { return l.call(l.shutdown) }
