/*
 * Copyright (c) Honda Motor Co., Ltd. All rights reserved.
 *
 * HondaKeyModule.h — Key Management: KeyEvent Delivery r4.05 and
 * KeyEvent Control r2.01.
 *
 * Takes the steering switch as the VIP judges it, which usrcmmd broadcasts
 * to every libusrcmm client and onCreate() subscribes to when built with
 * HONDA_KEY_USRCMM: the touch pads (GestureJudgementResultNtf, SoC-SYS
 * command cat 0x00 OPC 0x36) and Honda's LIN steering switch
 * (SteeringSwitchResultNtf, OPC 0x38). Also the key records of the key socket
 * (onKeyRecord()), and what the VHAL debug command injects
 * (HondaKeyInject.h), and reports them as the sheets ask:
 *
 *   HW_KEY_INPUT            {action, keycode, MAIN} for a push key
 *   HW_CUSTOM_INPUT         {event code, MAIN, repeat}: a volume swipe
 *                           with its detents, or the cancel of a key
 *                           (2000 + keycode)
 *   HONDA_DISABLE_KEYEVENT  true holds every key event back and cancels
 *                           a key that is down; false lets them through
 *   HW_ROTARY_INPUT         registered, never notified (Delivery r4.05:
 *                           notification to the framework is suppressed)
 *
 * A key that is down when the module starts or resumes is not reported,
 * nor is its release. A key down for 30 s without a release is cancelled.
 * Events are stamped when they are published; an input's own timestamp is
 * not used, as the key socket's is a 32-bit truncation the property store
 * would refuse as older than the value it holds.
 */
#pragma once

#include <honda/oem/modules/HondaModuleBase.h>

#include <cstddef>
#include <cstdint>
#include <map>
#include <mutex>
#include <set>
#include <string>

namespace honda {
namespace oem {
namespace modules {

constexpr int32_t kHwKeyInput = 0x11410A10;
constexpr int32_t kHwRotaryInput = 0x11410A20;
constexpr int32_t kHwCustomInput = 0x11410A30;
constexpr int32_t kHondaDisableKeyEvent = 0x21201081;

// VehicleHwKeyInputAction.
constexpr int32_t kKeyActionDown = 0;
constexpr int32_t kKeyActionUp = 1;

// HW_CUSTOM_INPUT: the cancel code of a key is this plus its keycode.
constexpr int32_t kKeyCancelBase = 2000;
// HW_CUSTOM_INPUT repeat counter range; a swipe outside it is discarded.
constexpr int32_t kKeyRepeatMax = 10;
constexpr int32_t kKeyFailsafeMs = 30000;

// The VIP command carrying the steering switch result.
constexpr unsigned int kVipCategorySystem = 0x00U;
constexpr unsigned int kVipGestureResult = 0x36U;

// GestureJudgementResultNtf: 16 bytes, big-endian. Each side is a 4-byte
// gesture bit pattern, the swipe count, the switch area (1-10 = A-J) and
// two reserved bytes; bytes 0-7 are the Dynamic (right) pad, 8-15 the
// Multimedia (left) pad.
constexpr std::size_t kGestureResultSize = 16U;
constexpr std::size_t kGestureMultimediaOffset = 8U;
constexpr uint32_t kGesturePush = 0x00000020U;
constexpr uint32_t kGestureLongPush = 0x00000040U;
constexpr uint32_t kGestureSwipe = 0x00000200U;

// SteeringSwitchResultNtf: 40 bytes. Byte 0 OEM, byte 1 steering type,
// bytes 8-39 the operation information of that OEM and type; the Honda LIN
// switch is OEM 0x02, pattern 1 (0x00). Of its fields, the ones the 26M key
// list settles (decision K6 of integration/reports/key-audit.md):
//   byte 8   L commander push   1 pressed   KEYCODE_VOLUME_MUTE
//   byte 9   VR_TALK push       1 pressed   KEYCODE_VOICE_ASSIST
//   byte 11  L commander roll   0x01-0x07 up 1-7, 0x09-0x0F down 7-1,
//                               others released: HW_CUSTOM_INPUT
//                               1002 / 1001 with the count as repeat
//   byte 14  SEEK               0x01 right KEYCODE_MEDIA_NEXT,
//                               0x02 left KEYCODE_MEDIA_PREVIOUS
// The other fields (R commander, ADAS, 5-Way switches, faults, type) are
// not taken.
constexpr unsigned int kVipSteeringSwitchResult = 0x38U;
constexpr std::size_t kSteeringSwitchResultSize = 40U;
constexpr uint8_t kSteeringOemHonda = 0x02U;
constexpr uint8_t kSteeringPatternHondaLin = 0x00U;
constexpr std::size_t kLinCommanderLPush = 8U;
constexpr std::size_t kLinVrTalk = 9U;
constexpr std::size_t kLinCommanderLRoll = 11U;
constexpr std::size_t kLinSeek = 14U;

// What a Multimedia-pad area reports: a push key (keycode), a swipe
// (HW_CUSTOM_INPUT event code), or both. 0 = nothing.
struct HondaKeyArea {
    uint8_t area;
    int32_t keycode;
    int32_t swipeEvent;
};

// The 26M key list (<- List of keycodes _26M, <- List of event codes
// _26M) on the switch areas of the gesture area table.
const HondaKeyArea* keyAreaFor(uint8_t area);

class HondaKeyModule : public HondaModuleBase {
public:
    HondaKeyModule(::honda::oem::VehiclePropertyStore* propStore,
                   ::honda::oem::IVehicleHardware* vehicleHal);
    ~HondaKeyModule() override;

    std::string getName() const override { return "honda_key"; }

    bool isManagedProperty(int32_t propId) override;
    void onCreate() override;

    VehiclePropValuePtr get(const VehiclePropValue& request,
                            StatusCode* outStatus) override;
    // HONDA_DISABLE_KEYEVENT; an HW_KEY_INPUT write {action, keycode} is
    // taken as a key record. HW_CUSTOM_INPUT and HW_ROTARY_INPUT are
    // read-only.
    StatusCode set(const VehiclePropValue& value) override;
    // An HW_KEY_INPUT value {action, keycode, ...} the platform's key
    // socket decoded and routed here, taken as a key record.
    bool setPropertyFromVehicle(const VehiclePropValue& value) override;

    // A VIP command from libusrcmm; only GestureJudgementResultNtf and
    // SteeringSwitchResultNtf are taken, the rest is ignored (false).
    bool onVipCommand(unsigned int category, unsigned int opc, const uint8_t* data,
                      std::size_t length);
    // A GestureJudgementResultNtf payload. False if it is not 16 bytes.
    bool onGestureResult(const uint8_t* payload, std::size_t size);
    // A SteeringSwitchResultNtf payload. False if it is not 40 bytes or not
    // the Honda LIN switch (OEM 0x02, pattern 1). The resend of an unchanged
    // state every 1000 ms reports nothing: keys are states, and a roll is
    // reported once, when its field changes to a count (decision K7).
    bool onSteeringSwitchResult(const uint8_t* payload, std::size_t size);
    // A key socket record: VehicleHwKeyInputAction and an Android keycode.
    bool onKeyRecord(int32_t action, int32_t keycode);
    // An HW_CUSTOM_INPUT event other than a key's cancel (the steering
    // volume rotation 1001 / 1002) with its repeat counter; outside 0-10 it
    // is discarded with its log row. Held back while key events are
    // disabled. False for an event code <= 0.
    bool onCustomEvent(int32_t event, int32_t repeat);
    // The next input is not the first after start or resume: a key it
    // presses is reported. For injected input, whose source is live.
    void markInputLive();

    // Resume: HONDA_DISABLE_KEYEVENT back to false, keys down now are
    // not reported.
    void onPowerStateChanged(bool fullPower) override;

    // The module the platform relays key input to; nullptr before
    // onCreate().
    static HondaKeyModule* instance();

private:
    struct HeldKey {
        bool reported = false;   // ACTION_DOWN went out
        bool cancelled = false;  // its cancel went out; no ACTION_UP
        uint32_t gen = 0;
    };
    void pressLocked(int32_t keycode);
    // A key found down at the first input after start or resume: held, but
    // neither it nor its release is reported.
    void holdUnreportedLocked(int32_t keycode);
    void releaseLocked(int32_t keycode);
    void failsafe(int32_t keycode, uint32_t gen);
    void cancelLocked(int32_t keycode, HeldKey& key);
    void reportKey(int32_t action, int32_t keycode);
    void reportCustom(int32_t event, int32_t repeat);
    void startLocked();

    std::mutex mKeyMutex;
    std::map<int32_t, HeldKey> mHeld;
    uint32_t mGen = 0;
    bool mDisabled = false;
    // True until the first input after start or resume.
    bool mStarting = true;
    // The key the Multimedia pad holds down; 0 = none.
    int32_t mPadKey = 0;
    // The keys the LIN switch holds down, and its L commander roll field as
    // last received (0 = released).
    std::set<int32_t> mLinKeys;
    uint8_t mLinRoll = 0;
    // libusrcmm's handle; nullptr when not started.
    void* mUsrCmm = nullptr;
};

}  // namespace modules
}  // namespace oem
}  // namespace honda
