/*
 * Copyright (c) Honda Motor Co., Ltd. All rights reserved.
 *
 * HondaVendorPermissionsModule.h — registers the one
 * SUPPORT_CUSTOMIZE_VENDOR_PERMISSION config.
 *
 * WHY A MODULE AT ALL
 * The permission config has to be registered by somebody, and every
 * other config in this tree is registered by the domain module that
 * owns those properties. These triples belong to no domain — they are
 * the payload of a single AOSP property covering all of them — so
 * without this module makeHondaVendorPermissionConfig() has no caller
 * and every Honda vendor property silently keeps
 * CAR_VENDOR_EXTENSION. That is precisely the failure this work
 * started from (0x2140b05a, "Missing required permissions to access
 * property"), so it is wired in rather than left as a step someone has
 * to remember at integration.
 *
 * It owns NO properties: isManagedProperty() is always false. The
 * property is SYSTEM group, READ, served from the store by the base
 * module like any other registered config — this module only puts the
 * config there.
 *
 * ── PANASONIC MUST DROP THEIRS ───────────────────────────────────────
 * Only one SUPPORT_CUSTOMIZE_VENDOR_PERMISSION config can exist:
 * VehiclePropertyStore keys records by propId, and initStaticConfig()
 * skips a property the store already holds. Panasonic declares one in
 * kVehiclePropertiesCommon[]. Whichever registers FIRST wins, and the
 * loser's whole configArray is discarded without a word.
 *
 * So this module registering is not by itself sufficient — the entry in
 * kVehiclePropertiesCommon[] has to be removed. If both remain, the
 * outcome depends on FunctionStore ordering, which is exactly the kind
 * of thing that works in one build and not the next.
 *
 * Panasonic's VENDOR_REQUIRED_POWER_COMPONENT_STATES is not merged in
 * here: its propId (0x21410100) collided with HONDA_HVAC_FAN_SPEED,
 * Honda's property took precedence, and Panasonic dropped theirs.
 *
 * This is not hypothetical — it is what happens today. On target,
 * Panasonic registered 0x11200F05 at boot+09.163 and ours was skipped
 * 31 ms later, discarding all of Honda's triples and leaving ~1835
 * vendor propIds on CAR_VENDOR_EXTENSION. So onCreate() asks the store
 * FIRST and logs at ERROR when it finds the property already there,
 * instead of leaving that to be inferred from a flood of
 * "no custom vendor read permission" lines much later in the boot.
 */
#pragma once

#include <honda/oem/modules/HondaModuleBase.h>

#include <cstdint>
#include <string>

namespace honda {
namespace oem {
namespace modules {

class HondaVendorPermissionsModule : public HondaModuleBase {
public:
    HondaVendorPermissionsModule(::honda::oem::VehiclePropertyStore* propStore,
                                 ::honda::oem::IVehicleHardware* vehicleHal);
    ~HondaVendorPermissionsModule() override;

    std::string getName() const override { return "honda_vendor_permissions"; }

    // Owns no properties — the config it registers describes others.
    bool isManagedProperty(int32_t /*propId*/) override { return false; }

    // Registers the single SUPPORT_CUSTOMIZE_VENDOR_PERMISSION config.
    void onCreate() override;

    // True when someone already registered 0x11200F05, so initStaticConfig()
    // will skip ours and the whole configArray is lost. Virtual so a test
    // can force the "Panasonic won" path.
    virtual bool configAlreadyRegistered() const;

    // Nothing is routed here; the base contracts are kept explicit
    // rather than inherited so the intent is not mistaken for an
    // oversight.
    VehiclePropValuePtr get(const VehiclePropValue& request,
                            StatusCode* outStatus) override;
    StatusCode set(const VehiclePropValue& value) override;
    bool setPropertyFromVehicle(const VehiclePropValue& value) override;
};

}  // namespace modules
}  // namespace oem
}  // namespace honda
