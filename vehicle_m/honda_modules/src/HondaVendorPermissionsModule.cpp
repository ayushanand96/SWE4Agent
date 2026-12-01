/*
 * Copyright (c) Honda Motor Co., Ltd. All rights reserved.
 *
 * HondaVendorPermissionsModule.cpp — see the header for why the
 * SUPPORT_CUSTOMIZE_VENDOR_PERMISSION config is registered by a module
 * of its own, and for what Panasonic has to remove on their side.
 */
// LOG_TAG must be defined BEFORE any include — same reason as the
// generated domain modules: Panasonic's Logger.h concatenates it, and
// liblog defines it as NULL when unset.
#define LOG_TAG "HondaVendorPermissionsModule"

#include <honda/oem/modules/HondaVendorPermissionsModule.h>

#include <honda/oem/modules/DefaultConfigHondaVendorPermissions.h>

#if defined(__ANDROID__)
#include <log/log.h>
#else
#include <cstdio>
#endif

namespace honda {
namespace oem {
namespace modules {

HondaVendorPermissionsModule::HondaVendorPermissionsModule(
        ::honda::oem::VehiclePropertyStore* propStore,
        ::honda::oem::IVehicleHardware* vehicleHal)
    : HondaModuleBase(propStore, vehicleHal) {}
HondaVendorPermissionsModule::~HondaVendorPermissionsModule() = default;

bool HondaVendorPermissionsModule::configAlreadyRegistered() const {
    // Someone registered 0x11200F05 before us — initStaticConfig() will
    // skip ours and our whole configArray is lost.
    return mPropStore != nullptr &&
      mPropStore->getPropConfig(kSupportCustomizeVendorPermissionPropId).ok();
}

void HondaVendorPermissionsModule::onCreate() {
    // Ask BEFORE registering. Registration is first-writer-wins and
    // Panasonic declare this same property in kVehiclePropertiesCommon[];
    // if theirs got in first, initStaticConfig() silently drops ours and
    // every one of these properties keeps CAR_VENDOR_EXTENSION. Observed
    // on target exactly that way — their config at 09.163, ours skipped
    // at 09.194 — so this is reported as an error rather than inferred
    // later from a fleet of "no custom vendor read permission" lines.
    const bool lost = configAlreadyRegistered();

    const ::honda::oem::ConfigDeclaration cfg =
        makeHondaVendorPermissionConfig();
    initStaticConfig(&cfg, 1);

    const int triples = static_cast<int>(cfg.config.configArray.size() / 3);
    if (lost) {
#if defined(__ANDROID__)
        (void)__android_log_print(
            ANDROID_LOG_ERROR, "honda_vendor_permissions",
            "SUPPORT_CUSTOMIZE_VENDOR_PERMISSION (0x%08X) was ALREADY "
            "registered — our %d properties were DISCARDED and will fall back "
            "to CAR_VENDOR_EXTENSION. Remove the entry from Panasonic's "
            "kVehiclePropertiesCommon[].",
            kSupportCustomizeVendorPermissionPropId, triples);
#else
        (void)std::fprintf(
            stderr,
            "E/honda_vendor_permissions: SUPPORT_CUSTOMIZE_VENDOR_PERMISSION "
            "(0x%08X) was ALREADY registered — our %d properties were "
            "DISCARDED\n",
            kSupportCustomizeVendorPermissionPropId, triples);
#endif
        return;
    }
#if defined(__ANDROID__)
    (void)__android_log_print(
        ANDROID_LOG_INFO, "honda_vendor_permissions",
        "registered SUPPORT_CUSTOMIZE_VENDOR_PERMISSION (0x%08X) with %d "
        "properties",
        kSupportCustomizeVendorPermissionPropId, triples);
#else
    (void)std::fprintf(
        stderr,
        "I/honda_vendor_permissions: registered "
        "SUPPORT_CUSTOMIZE_VENDOR_PERMISSION (0x%08X) with %d properties\n",
        kSupportCustomizeVendorPermissionPropId, triples);
#endif
}

// isManagedProperty() is always false, so the FunctionStore never routes
// anything here. These bodies exist to make that explicit rather than
// leaving inherited behaviour to be read as an oversight.
VehiclePropValuePtr HondaVendorPermissionsModule::get(
        const VehiclePropValue& /*request*/, StatusCode* outStatus) {
    if (outStatus != nullptr) {
        *outStatus = StatusCode::INVALID_ARG;
    }
    return nullptr;
}

StatusCode HondaVendorPermissionsModule::set(const VehiclePropValue& /*value*/) {
    return StatusCode::INVALID_ARG;
}

bool HondaVendorPermissionsModule::setPropertyFromVehicle(
        const VehiclePropValue& /*value*/) {
    return false;
}

}  // namespace modules
}  // namespace oem
}  // namespace honda
