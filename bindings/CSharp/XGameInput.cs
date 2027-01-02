// XGameInput.cs
// Managed P/Invoke bindings for XGameInput.
// Native declarations based on XGameInput.h.
//
// These bindings were machine-generated.
// I'll replace them with proper ones later.
// This should be enough to get things going for now.

using System;
using System.Runtime.InteropServices;

namespace XGameInput
{
    public static class XGameInputNative
    {
        public const string LibraryName = "XGameInput";

        public const uint SUCCESS = 0;
        public const uint ERROR_BAD_ARGUMENTS = 160;
        public const uint ERROR_DEVICE_NOT_CONNECTED = 1167;

        public const int PLAYER_MAX = 8;
        public const int TOUCHPAD_MAX_FINGERS = 5;
        public const int MOTION_SENSORS_AXIS = 3;

        public const float GAMEPAD_STICK_DEADZONE = 0.05f;
        public const float GAMEPAD_TRIGGER_THRESHOLD = 0.12f;

        // Winapi maps to stdcall on Windows and the platform default (cdecl)
        // on Unix-like platforms, matching XGAMEINPUT_API in the native header.
        [DllImport(LibraryName, EntryPoint = "XGameInputGetState",
            CallingConvention = CallingConvention.Winapi, ExactSpelling = true)]
        public static extern uint GetState(uint playerIndex, out Gamepad gamepad);

        [DllImport(LibraryName, EntryPoint = "XGameInputSetState",
            CallingConvention = CallingConvention.Winapi, ExactSpelling = true)]
        public static extern uint SetState(uint playerIndex, in Vibration vibration);

        [DllImport(LibraryName, EntryPoint = "XGameInputGetCapabilities",
            CallingConvention = CallingConvention.Winapi, ExactSpelling = true)]
        public static extern uint GetCapabilities(uint playerIndex, out Capabilities capabilities);

        [DllImport(LibraryName, EntryPoint = "XGameInputGetBatteryInfo",
            CallingConvention = CallingConvention.Winapi, ExactSpelling = true)]
        public static extern uint GetBatteryInfo(uint playerIndex, out BatteryInformation batteryInfo);

        [DllImport(LibraryName, EntryPoint = "XGameInputGetSteamHandle",
            CallingConvention = CallingConvention.Winapi, ExactSpelling = true)]
        public static extern uint GetSteamHandle(uint playerIndex, out ulong inputHandle);

        [DllImport(LibraryName, EntryPoint = "XGameInputSetLED",
            CallingConvention = CallingConvention.Winapi, ExactSpelling = true)]
        public static extern uint SetLED(uint playerIndex, in GamepadLed rgb);

        [DllImport(LibraryName, EntryPoint = "XGameInputGetTouchpad",
            CallingConvention = CallingConvention.Winapi, ExactSpelling = true)]
        public static extern uint GetTouchpad(uint playerIndex, uint touchpadIndex, out Touchpad touchpad);

        [DllImport(LibraryName, EntryPoint = "XGameInputGetMotionSensors",
            CallingConvention = CallingConvention.Winapi, ExactSpelling = true)]
        public static extern uint GetMotionSensors(uint playerIndex, out MotionSensors sensors);

        [DllImport(LibraryName, EntryPoint = "XGameInputGetCapSense",
            CallingConvention = CallingConvention.Winapi, ExactSpelling = true)]
        public static extern uint GetCapSense(uint playerIndex, out CapSense capSense);

        [DllImport(LibraryName, EntryPoint = "XGameInputSetTriggerEffect",
            CallingConvention = CallingConvention.Winapi, ExactSpelling = true)]
        public static extern uint SetTriggerEffect(
            uint playerIndex,
            TriggerEffect trigger,
            TriggerEffectMode mode,
            in TriggerEffectParam effectParam);

        // The native API permits a null effect parameter when mode is Off.
        [DllImport(LibraryName, EntryPoint = "XGameInputSetTriggerEffect",
            CallingConvention = CallingConvention.Winapi, ExactSpelling = true)]
        public static extern uint SetTriggerEffectOff(
            uint playerIndex,
            TriggerEffect trigger,
            TriggerEffectMode mode,
            IntPtr effectParam);

        [DllImport(LibraryName, EntryPoint = "XGameInputTurnOff",
            CallingConvention = CallingConvention.Winapi, ExactSpelling = true)]
        public static extern uint TurnOff(uint playerIndex);

        [DllImport(LibraryName, EntryPoint = "XGameInputShutdown",
            CallingConvention = CallingConvention.Winapi, ExactSpelling = true)]
        public static extern uint Shutdown();
    }

    [Flags]
    public enum GamepadButtons : uint
    {
        None = 0,
        South = 1u << 0,
        East = 1u << 1,
        West = 1u << 2,
        North = 1u << 3,
        Select = 1u << 4,
        Guide = 1u << 5,
        Start = 1u << 6,
        LeftStick = 1u << 7,
        RightStick = 1u << 8,
        LeftShoulder = 1u << 9,
        RightShoulder = 1u << 10,
        DPadUp = 1u << 11,
        DPadDown = 1u << 12,
        DPadLeft = 1u << 13,
        DPadRight = 1u << 14,
        RightPaddle1 = 1u << 15,
        LeftPaddle1 = 1u << 16,
        RightPaddle2 = 1u << 17,
        LeftPaddle2 = 1u << 18,
        Touchpad = 1u << 19,
        Misc1 = 1u << 20,
        Misc2 = 1u << 21,
        Misc3 = 1u << 22,
        Misc4 = 1u << 23,
        Misc5 = 1u << 24,
        Misc6 = 1u << 25
    }

    [Flags]
    public enum CapabilityFlags : ushort
    {
        None = 0,
        Wireless = 1 << 0,
        HasRumble = 1 << 1,
        HasTriggerRumble = 1 << 2,
        HasLed = 1 << 3,
        HasPlayerLed = 1 << 4,
        HasTouchpad = 1 << 5,
        HasAccel = 1 << 6,
        HasGyro = 1 << 7,
        HasCapSenseStick = 1 << 8,
        HasCapSenseGrip = 1 << 9
    }

    public enum GamepadType
    {
        Unknown = 0,
        Xbox360,
        XboxOne,
        PS3,
        PS4,
        PS5,
        SwitchPro,
        Steam,
        Wii
    }

    public enum BatteryState
    {
        Unknown = 0,
        Charged,
        Charging,
        Discharging
    }

    public enum TriggerEffect
    {
        Both = 0,
        Left,
        Right
    }

    public enum TriggerEffectMode
    {
        Off = 0,
        Feedback,
        Weapon,
        Vibration
    }

    [StructLayout(LayoutKind.Sequential)]
    public struct Gamepad
    {
        public GamepadButtons Buttons;
        public float TriggerLeft;
        public float TriggerRight;
        public float StickLeftX;
        public float StickLeftY;
        public float StickRightX;
        public float StickRightY;
    }

    [StructLayout(LayoutKind.Sequential)]
    public struct Vibration
    {
        public float LeftMotorSpeed;
        public float RightMotorSpeed;
        public float LeftTriggerSpeed;
        public float RightTriggerSpeed;
        public uint Duration;
    }

    [StructLayout(LayoutKind.Sequential)]
    public struct GamepadLed
    {
        public byte Red;
        public byte Green;
        public byte Blue;

        public GamepadLed(byte red, byte green, byte blue)
        {
            Red = red;
            Green = green;
            Blue = blue;
        }
    }

    [StructLayout(LayoutKind.Sequential)]
    public struct BatteryInformation
    {
        public BatteryState State;

        // 0-100; 255 represents the native API's documented -1 sentinel.
        public byte Percent;
        public bool PercentageUnavailable => Percent == byte.MaxValue;
    }

    [StructLayout(LayoutKind.Sequential)]
    public struct Capabilities
    {
        public GamepadType Type;
        public ushort VendorId;
        public ushort ProductId;
        public ushort ProductVersion;
        public CapabilityFlags Flags;
        public uint NumberOfButtons;
        public byte NumberOfAxes;
        public byte NumberOfTouchpads;
    }

    [StructLayout(LayoutKind.Sequential)]
    public struct TouchpadFinger
    {
        [MarshalAs(UnmanagedType.I1)]
        public bool Down;
        public float X;
        public float Y;
        public float Pressure;
    }

    [StructLayout(LayoutKind.Sequential)]
    public struct Touchpad
    {
        public byte FingerCount;

        [MarshalAs(UnmanagedType.ByValArray, SizeConst = XGameInputNative.TOUCHPAD_MAX_FINGERS,
            ArraySubType = UnmanagedType.Struct)]
        public TouchpadFinger[] Fingers;

        public static Touchpad Create() => new Touchpad
        {
            Fingers = new TouchpadFinger[XGameInputNative.TOUCHPAD_MAX_FINGERS]
        };
    }

    [StructLayout(LayoutKind.Sequential)]
    public struct MotionSensors
    {
        [MarshalAs(UnmanagedType.ByValArray, SizeConst = XGameInputNative.MOTION_SENSORS_AXIS)]
        public float[] Accel;
        public float AccelRate;

        [MarshalAs(UnmanagedType.ByValArray, SizeConst = XGameInputNative.MOTION_SENSORS_AXIS)]
        public float[] AccelLeft;
        public float AccelLeftRate;

        [MarshalAs(UnmanagedType.ByValArray, SizeConst = XGameInputNative.MOTION_SENSORS_AXIS)]
        public float[] AccelRight;
        public float AccelRightRate;

        [MarshalAs(UnmanagedType.ByValArray, SizeConst = XGameInputNative.MOTION_SENSORS_AXIS)]
        public float[] Gyro;
        public float GyroRate;

        [MarshalAs(UnmanagedType.ByValArray, SizeConst = XGameInputNative.MOTION_SENSORS_AXIS)]
        public float[] GyroLeft;
        public float GyroLeftRate;

        [MarshalAs(UnmanagedType.ByValArray, SizeConst = XGameInputNative.MOTION_SENSORS_AXIS)]
        public float[] GyroRight;
        public float GyroRightRate;

        public static MotionSensors Create() => new MotionSensors
        {
            Accel = new float[3],
            AccelLeft = new float[3],
            AccelRight = new float[3],
            Gyro = new float[3],
            GyroLeft = new float[3],
            GyroRight = new float[3]
        };
    }

    [StructLayout(LayoutKind.Sequential)]
    public struct CapSense
    {
        [MarshalAs(UnmanagedType.I1)] public bool StickLeft;
        [MarshalAs(UnmanagedType.I1)] public bool StickRight;
        [MarshalAs(UnmanagedType.I1)] public bool GripLeft;
        [MarshalAs(UnmanagedType.I1)] public bool GripRight;
    }

    [StructLayout(LayoutKind.Sequential)]
    public struct TriggerEffectParam
    {
        public byte Position;
        public byte Strength;
        public byte Amplitude;
        public byte Frequency;
        public byte Start;
        public byte End;
    }
}
