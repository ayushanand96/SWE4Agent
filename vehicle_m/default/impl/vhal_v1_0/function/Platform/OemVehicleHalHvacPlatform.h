/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2025
 *
 * OemVehicleHalHvacPlatform.h
 *
 * Platform HVAC HAL module.
 *
 * Key design decisions vs hvac_ChangedToSupportWaG:
 *   • Inherits OemVehicleHalCommon ONLY – no VehicleExtHvacHal.
 *   • No mClientState / mGrayOutMap / HvacService dependency.
 *   • TX: set() → validate → write PropStore → XML-encode → write_CanData() → doHalEvent()
 *   • RX: callbackFunc() → SetVehicleSignal() → XML-decode → setPropertyFromVehicle()
 */

#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_hvacPlatform_OemVehicleHalHvacPlatform_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_hvacPlatform_OemVehicleHalHvacPlatform_H_

#include <map>
#include <unordered_set>
#include <functional>
#include <vector>
#include <memory>
#include <utils/SystemClock.h>
#include <VehiclePropertyStore.h>
#include "OemVehicleHalCommon.h"
#include "OemVehicleHalHvacPlatformDataParser.h"

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace hvac_platform {

using namespace android;
using namespace android::hardware;
using namespace android::hardware::automotive::vehicle;
using namespace vendor;
using namespace std::placeholders;

/* Symbolic module name reported to FunctionStore / logging */
#define HAL_FUNC_ID_HVAC_PLATFORM  "hvac_platform"

class OemVehicleHalHvacPlatform : public OemVehicleHalCommon
{
public:
    /**
     * @brief Constructs the Platform HVAC HAL module instance.
     * @details This function is responsible for:
     *          - Forwarding propStore/vehicleHal to OemVehicleHalCommon.
     *          - Allocating the owned OemVehicleHvacPlatformDataParser.
     * @param propStore Pointer to the shared VehiclePropertyStore instance.
     * @param vehicleHal Pointer to the IVehicleHardware instance used for CAN I/O.
     * @return None (constructor).
     */
    /* Takes the owner dispatch. Used for a property HondaHvacModule
       registers and this module only decodes — see RX STEP 7. */
    void setVehicleRouter(
            const std::function<bool(const VehiclePropValue&)>& route) override
    {
        mRouteToOwner = route;
    }

    OemVehicleHalHvacPlatform(VehiclePropertyStore* propStore,
                               IVehicleHardware*     vehicleHal);
    /**
     * @brief Destroys the Platform HVAC HAL module instance.
     * @details This function is responsible for:
     *          - Deleting the owned OemVehicleHvacPlatformDataParser instance.
     * @return None (destructor).
     */
    virtual ~OemVehicleHalHvacPlatform();

    /* ── OemVehicleHalCommon interface ──────────────────────────────────────────── */
    /**
     * @brief Registers XML-driven HVAC properties and subscribes to CAN callbacks.
     * @details This function is responsible for:
     *          - Calling initDynamicConfig() to register every XML property.
     *          - Registering callbackFunc() for inbound CAN frames.
     * @return None.
     */
    void onCreate() override;

    /**
     * @brief Returns the current value of an HVAC property from PropStore.
     * @details This function is responsible for:
     *          - Rejecting unsupported properties with NOT_AVAILABLE.
     *          - Reading owned properties from mPropStore and reporting
     *            INVALID_ARG if the read fails.
     * @param requestedPropValue The VehiclePropValue identifying the request.
     * @param outStatus Output parameter set to the resulting StatusCode.
     * @return A VehiclePropValuePtr with the current value, or nullptr.
     */
    VehiclePropValuePtr get(const VehiclePropValue& requestedPropValue,
                            StatusCode*             outStatus) override;

    /**
     * @brief set() – TX entry point.
     * @details This function is responsible for:
     *          - Called by the VHAL framework when CarService wants to change
     *            an HVAC property. Does NOT call into HvacService.
     *          - Validating ownership/readonly/type, writing PropStore,
     *            encoding the value as a CAN frame, and sending it directly
     *            to VIP via write_CanData(), then notifying CarService.
     * @param propValue The VehiclePropValue supplied by the VHAL framework.
     * @return StatusCode indicating success or the specific failure reason.
     */
    StatusCode set(const VehiclePropValue& propValue) override;

    /**
     * @brief setPropertyFromVehicle() – RX write-back.
     * @details This function is responsible for:
     *          - Called from SetVehicleSignal() after decoding an inbound
     *            CAN frame.
     *          - Writing the decoded value to PropStore and notifying
     *            CarService.
     * @param propValue The decoded VehiclePropValue to persist and publish.
     * @return true on success; false if validation or the write failed.
     */
    bool setPropertyFromVehicle(const VehiclePropValue& propValue) override;

    /**
     * @brief Reports whether a property ID is owned by this module.
     * @details This function is responsible for:
     *          - O(1) lookup of propId in the XML-driven mSupportedProps set.
     * @param propId The AOSP property ID to check.
     * @return true if owned by this module; false otherwise.
     */
    bool        isOwnedProperty(int32_t propId) override;
    /**
     * @brief Reports whether a property ID is managed by this module.
     * @details This function is responsible for:
     *          - Delegating to isOwnedProperty() (owned == managed here).
     * @param propId The AOSP property ID to check.
     * @return true if managed by this module; false otherwise.
     */
    bool        isManagedProperty(int32_t propId) override;
    /**
     * @brief Returns the module's symbolic name used for FunctionStore registration and logging.
     * @details This function is responsible for:
     *          - Returning the compile-time constant HAL_FUNC_ID_HVAC_PLATFORM.
     * @return The module's name string.
     */
    std::string getName() const override { return HAL_FUNC_ID_HVAC_PLATFORM; }

    /**
     * @brief SetVehicleSignal() – RX entry point.
     * @details This function is responsible for:
     *          - Invoked by the canCallback broadcast for every inbound CAN
     *            frame.
     *          - Filtering, validating, diffing, decoding, and publishing
     *            every changed signal in the frame, then updating the RX
     *            cache for future change detection.
     * @param type Frame type identifier supplied by vehiclehald.
     * @param candata The received CAN/CAN-FD frame to process.
     * @return None.
     */
    void SetVehicleSignal(int type, const struct canfd_frame& candata);

    /* For a property another component registers and this file wires for
       transmit: the number of frames its signals span (0 = not wired
       here), and sending frame `index` of them, in txFramesFor() order,
       encoded from value, or with every field 0 when zero is set. */
    size_t txFrameCount(int32_t propId) const;
    StatusCode transmitFrameFor(const VehiclePropValue& value, bool zero, size_t index);

    /* Called with the id of every frame this module accepts, changed or
       not, so the owner of a property can judge its interruption. */
    void setFrameObserver(const std::function<void(uint32_t)>& observer)
    {
        mFrameObserver = observer;
    }

    /* The next copy of the frame is decoded in full. */
    void forgetRxFrame(uint32_t frameId);

    /* For a component that plans its own fields and sends them by signal
       id: the TX frame a signal is defined in (0 = none here), and sending
       frame frameId with each (signal id, raw) of fields written into it
       as given. */
    uint32_t txFrameOfSignal(int32_t signalId) const;
    StatusCode transmitSignals(uint32_t frameId, const vector<pair<int32_t, int32_t>>& fields);

private:
    std::function<void(uint32_t)> mFrameObserver;
    /* Shared property store instance used for get/set operations */
    VehiclePropertyStore*              mPropStore;
    /* Delivers a decoded value to the component that registered the
       property. Empty until OemVehicleHal hands it over, and unused for
       the properties this module registers itself. */
    std::function<bool(const VehiclePropValue&)> mRouteToOwner;
    /* Owned data parser instance for CAN frame encoding/decoding */
    OemVehicleHvacPlatformDataParser*  mDataParser;

    /* ── XML-driven property sets (built in onCreate from getPropertyConfigs()) ─ */
    /* Props registered from XML */
    std::unordered_set<int32_t> mSupportedProps;
    /* Subset: readonly='1' in XML */
    std::unordered_set<int32_t> mReadOnlyProps;

    /* ── Init helpers ────────────────────────────────────────────────────────── */
    /**
     * @brief Registers every HVAC platform property parsed from the XML.
     * @details This function is responsible for:
     *          - Populating mSupportedProps/mReadOnlyProps and calling
     *            setVehiclePropConfigFromXml() for each XmlPropertyConfig.
     * @return None.
     */
    void initDynamicConfig();
    /**
     * @brief Translates one XmlPropertyConfig into a registered VehiclePropConfig.
     * @details This function is responsible for:
     *          - Building the VehiclePropConfig/areaConfigs from XML data,
     *            registering it with PropStore, and writing initial values.
     * @param xpc The XmlPropertyConfig parsed from the XML <properties> block.
     * @return None.
     */
    void setVehiclePropConfigFromXml(const XmlPropertyConfig& xpc);

    /* ── Validation ──────────────────────────────────────────────────────────── */
    /**
     * @brief Validates a VehiclePropValue before it is written to PropStore.
     * @details This function is responsible for:
     *          - Checking config existence and value-type correctness.
     * @param propValue The VehiclePropValue to validate.
     * @return StatusCode::OK on success; StatusCode::INVALID_ARG otherwise.
     */
    StatusCode checkParam(const VehiclePropValue& propValue);

    /* ── RX helpers ──────────────────────────────────────────────────────────── */
    /**
     * @brief Validates an incoming CAN frame's DLC and compares it to the RX cache.
     * @details This function is responsible for:
     *          - Returning NG/DLC_ZERO/SAME/DLC_VARIABLE_LEN/OK based on the
     *            cached frame comparison.
     * @param candata The newly received CAN/CAN-FD frame to validate.
     * @return One of the HVAC_PLT_DATA_* result codes.
     */
    int checkCanData(const canfd_frame& candata);

    /* ── CAN callback (static → dispatches to SetVehicleSignal) ─────────────── */
    /**
     * @brief Static trampoline invoked by vehiclehald for every received CAN frame.
     * @details This function is responsible for:
     *          - Casting arg back to an OemVehicleHalHvacPlatform instance and
     *            dispatching to SetVehicleSignal().
     * @param arg Opaque pointer to the OemVehicleHalHvacPlatform instance.
     * @param type Frame type identifier supplied by vehiclehald.
     * @param candata The raw received CAN/CAN-FD frame.
     * @return None.
     */
    static void callbackFunc(void* const arg, const int type, const struct canfd_frame candata);
};

}  /* namespace hvac_platform */
}  /* namespace impl */
}  /* namespace V1_0 */
}  /* namespace vehicle_m */
}  /* namespace automotive */
}  /* namespace hardware */
}  /* namespace panasonic */
}  /* namespace vendor */

#endif /* vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_hvacPlatform_OemVehicleHalHvacPlatform_H_ */
