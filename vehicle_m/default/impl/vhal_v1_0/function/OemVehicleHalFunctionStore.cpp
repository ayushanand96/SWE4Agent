/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023-2024
 */
#define LOG_TAG "OemVehicleHalFunctionStore"

#include <android-base/macros.h>
#include "DefaultConfigCommon.h"
#include "OemVehicleHalFunctionStore.h"
#include "system/base/OemVehicleHalBase.h"
#include "OemVehicleHalCAN.h"
#include "OemVehicleHalIpc.h"
#include "app/user/OemVehicleHalUser.h"
#include "OemVehicleHalCar.h"
#include "OemVehicleHalKey.h"
#include "connectivity/splnavilib/OemVehicleHalSplnavilib.h"
#include "app/setting/OemVehicleHalSetting.h"
#include "vehicle/hvac/OemVehicleHalHvac.h"
#include "Platform/OemVehicleHalHvacPlatform.h"

#include <honda/oem/modules/HondaModules.h>
#include <honda/oem/modules/HondaModuleBase.h>
#include <honda/oem/ipc/HondaVehicleHalIpc.h>
#include <honda/oem/modules/HondaHvacPlatformLink.h>

#include <cstring>
#include <vector>

// // [Note] Activate for building sample implementation of OemVehicleHalSampleIpc START
// #include "OemVehicleHalSampleIpc.h"
// // [Note] Activate for building sample implementation of OemVehicleHalSampleIpc END

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {

/**
 * @fn OemVehicleHalFunctionStore::OemVehicleHalFunctionStore(VehiclePropertyStore* propStore, IVehicleHardware* VehicleHal)
 * @brief  Constructs for OemVehicleHalFunctionStore.
 * @param  propStore[in] : Pointer to the VehiclePropertyStore.
 * @param  VehicleHal[in] : Pointer to the VehicleHal.
 */
OemVehicleHalFunctionStore::OemVehicleHalFunctionStore(VehiclePropertyStore* const propStore, IVehicleHardware* const VehicleHal)
    : OemVehicleHalCommon(propStore, VehicleHal)
{
    mHalFunctions = {};
    mPropStore = propStore;
    mOemVehicleHal = VehicleHal;
    return;
}

/**
 * @fn OemVehicleHalFunctionStore::~OemVehicleHalFunctionStore()
 * @brief  Destructs an OemVehicleHalFunctionStore object.
 */
OemVehicleHalFunctionStore::~OemVehicleHalFunctionStore()
{
    /* The HVAC platform is deleted first: detach it from HondaHvacModule
     * before anything is deleted, so no frame or timer of the module
     * reaches it. */
    honda::oem::modules::attachHvacPlatform({});
    for (auto const halFunctions: mHalFunctions) {
        delete halFunctions;
    }
    mHalFunctions.clear();

    return;
}

/**
 * @fn OemVehicleHalFunctionStore::initialize()
 * @brief Initializes the OemVehicleHalFunctionStore by registering vehicle property configurations and initial values.
 */
void OemVehicleHalFunctionStore::initialize()
{
    // 管轄するVehiclePropertyのconfigと初期値をVehiclePropertyStoreに登録
//    constexpr size_t kPropertiesSize = sizeof(kVehiclePropertiesCommon) / sizeof(kVehiclePropertiesCommon[0]);
//    initStaticConfig(kVehiclePropertiesCommon, kPropertiesSize);

    // HAL function should be added below. >>>>>>>>>>>>
    // ── Vehicle modules ───────────────────────────────────────────────────────
    // CHANGED: replaced hvac::OemVehicleHalHvac with hvac_platform::OemVehicleHalHvacPlatform
    // Reason: hvac_ChangedToSupportWaG blocks in TX because it requires HvacService
    //         (mClientState never reaches ACTIVE on Wagoneer – HvacService absent).
    //         hvac_Platform drives TX directly from CarService via XML-encoded CAN frames.
    hvac_platform::OemVehicleHalHvacPlatform* const hvacPlatform =
            new hvac_platform::OemVehicleHalHvacPlatform(mPropStore, mOemVehicleHal);
    addFunction(hvacPlatform);

    // System
    addFunction(new can::OemVehicleHalCAN(mPropStore, mOemVehicleHal));
   // addFunction(new ipc::OemVehicleHalIpc(mPropStore, mOemVehicleHal));
    addFunction(new Car::OemVehicleHalCar(mPropStore, mOemVehicleHal));
    addFunction(new Key::OemVehicleHalKey(mPropStore, mOemVehicleHal));

    // App
    /******************* iveksler: commenting out these two apps for now */
  //  addFunction(new user::OemVehicleHalUser(mPropStore, mOemVehicleHal));
    addFunction(new setting::OemVehicleHalSetting(mPropStore, mOemVehicleHal));

    // Vehicle
    addFunction(new hvac::OemVehicleHalHvac(mPropStore, mOemVehicleHal));

	// Connectivity
    // addFunction(new splnavilib::OemVehicleHalSplnavilib(mPropStore, mOemVehicleHal));

    // HAL function should be added above. <<<<<<<<<<<<

    // Sample
    // // [Note] Activate for building sample implementation of OemVehicleHalSampleIpc START
    // addFunction(new sample::ipc::OemVehicleHalSampleIpc(mPropStore, mOemVehicleHal));
    // // [Note] Activate for building sample implementation of OemVehicleHalSampleIpc END


    // ----- Honda block -----
    // Honda domain modules per HAPPI specs.
    // Registered BEFORE base fallback, per VHALLLD.
    for (auto& m : honda::oem::modules::makeAllHondaModules(
        mPropStore, mOemVehicleHal)) {
        addFunction(m.release());
    }
    addFunction(new honda::oem::ipc::HondaVehicleHalIpc(mPropStore, mOemVehicleHal));
    // A Meter frame the Meter link forwards joins the frames received from
    // vehiclehald.
    IVehicleHardware* const vehicleHal = mOemVehicleHal;
    honda::oem::modules::HondaModuleBase::setMeterFrameSink(
            [vehicleHal](uint32_t canId, const std::vector<uint8_t>& data) {
                struct canfd_frame frame;
                (void)memset(&frame, 0x00, sizeof(frame));
                frame.can_id = (canId > CAN_SFF_MASK) ? (canId | CAN_EFF_FLAG) : canId;
                frame.len = static_cast<uint8_t>(data.size());
                (void)memcpy(frame.data, data.data(), data.size());
                queueCanFrameOn(vehicleHal, 0, frame);
                return true;
            });
    // HondaHvacModule's properties are wired in signalconf_hvac_platform.xml:
    // the platform encodes their writes and reports every frame it accepts.
    honda::oem::modules::attachHvacPlatform({
            [hvacPlatform](int32_t propId) { return hvacPlatform->txFrameCount(propId); },
            [hvacPlatform](const VehiclePropValue& value, bool zero, size_t index) {
                return hvacPlatform->transmitFrameFor(value, zero, index);
            },
            [hvacPlatform](uint32_t frameId) { hvacPlatform->forgetRxFrame(frameId); },
            [hvacPlatform](int32_t signalId) { return hvacPlatform->txFrameOfSignal(signalId); },
            [hvacPlatform](uint32_t frameId, const std::vector<std::pair<int32_t, int32_t>>& fields) {
                return hvacPlatform->transmitSignals(frameId, fields);
            }});
    hvacPlatform->setFrameObserver([](uint32_t frameId) {
        honda::oem::modules::hvacFrameReceived(frameId);
    });
    // -----------------------

    // System
    // (OemVehicleHalBase MUST be added at last for fallback.)
    addFunction(new base::OemVehicleHalBase(mPropStore, mOemVehicleHal));

}

std::vector<OemVehicleHalCommon*> OemVehicleHalFunctionStore::getAllFunctions()
{
    return mHalFunctions;
}

void OemVehicleHalFunctionStore::addFunction(OemVehicleHalCommon* const halFunction)
{
    halFunction->registerGetPropertyManagingFunctionNameCallback(
        std::bind(&OemVehicleHalFunctionStore::getPropertyManagingFunctionNameFromAllFunctions, this, std::placeholders::_1)
    );
    mHalFunctions.push_back(halFunction);
}

std::string OemVehicleHalFunctionStore::getPropertyManagingFunctionNameFromAllFunctions(int32_t propId)
{
    std::string functionName = "";

    for (auto const halFunction: mHalFunctions) {
        if (halFunction->isManagedProperty(propId)) {
            functionName = halFunction->getName();
            break;
        }
    }

    return functionName;
}

}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle_m
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor
