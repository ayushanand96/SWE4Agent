/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2025
 */

package vendor.panasonic.hardware.automotive.vehicle_m;

/*
 * Add for PowerManagement START ==========
 *
 *
 * Note:
 *   Substitution of CarPowerPolicy.
 *   These will be replaced with CarPowerPolicy on Android 12 or later.
 *
 *
 * List of power component ID.
 *   (Based on /frameworks/hardware/interfaces/automotive/powerpolicy/aidl/android/frameworks/automotive/powerpolicy/PowerComponent.aidl)
 */
@VintfStability
@Backing(type="int")
enum PowerComponent {
    DUMMY_0 = 0,
    /* Import from CarPowerPlicy START */
    /**
     * This is used to turn on/off audio through power policy.
     */
    AUDIO = 1,
    /**
     * This is used to turn on/off media playing/recording through power policy.
     */
    MEDIA = 2,
    /**
     * This is used to turn on/off display through power policy.
     */
    DISPLAY = 3,
    /**
     * This is used to turn on/off bluetooth through power policy.
     */
    BLUETOOTH = 4,
    /**
     * This is used to turn on/off WiFi network through power policy.
     */
    WIFI = 5,
    /**
     * This is used to turn on/off cellular network through power policy.
     */
    CELLULAR = 6,
    /**
     * This is used to turn on/off ethernet through power policy.
     */
    ETHERNET = 7,
    /**
     * This is used to turn on/off projection from other devices through power policy.
     */
    PROJECTION = 8,
    /**
     * This is used to turn on/off NFC through power policy.
     */
    NFC = 9,
    /**
     * This is used to turn on/off all inputs from users through power policy.
     */
    INPUT = 10,
    /**
     * This is used to turn on/off voice interaction through power policy.
     */
    VOICE_INTERACTION = 11,
    /**
     * This is used to turn on/off visual interaction through power policy.
     */
    VISUAL_INTERACTION = 12,
    /**
     * This is used to turn on/off trusted device detection through power policy.
     */
    TRUSTED_DEVICE_DETECTION = 13,
    /**
     * This is used to turn on/off location through power policy.
     */
    LOCATION = 14,
    /**
     * This is used to turn on/off microphone through power policy.
     */
    MICROPHONE = 15,
    /**
     * This is used to turn on/off CPU through power policy.
     * It will turn into off state when system goes into sleep state. It will be restored to on
     * state when system gets out of sleep state.
     */
    CPU = 16,
    /* Import from CarPowerPlicy END */

    /* Terminator */
    NUM,
}
