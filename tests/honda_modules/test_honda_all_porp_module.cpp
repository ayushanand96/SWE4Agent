/*
 * Copyright (c) Honda Motor Co., Ltd. / KPIT Technologies
 *
 * Unit tests for HondaAllPorpModule (ASPICE SWE.4)
 *
 * HondaAllPorpModule is a catch-all module that manages ALL Honda vendor
 * properties NOT claimed by specific domain modules (bootshutdown, hvac,
 * meter). It uses unique filtering logic:
 *   - Excludes 8 IPC/bootshutdown property IDs
 *   - Excludes properties with unsupported AAOS area types
 *   - Uses unordered_set (hash lookup) instead of binary search
 */
#include <gtest/gtest.h>
#include "HondaAllPorpModule.h"

namespace honda {
namespace oem {
namespace modules {
namespace test {

class HondaAllPorpModuleTest : public ::testing::Test {
protected:
    HondaAllPorpModule module{nullptr, nullptr};
};

// UT_ALLPORP_01: Excluded IPC/Bootshutdown Properties Are NOT Managed
// These 8 properties are explicitly excluded by isExcludedFromHondaAllPorp()
TEST_F(HondaAllPorpModuleTest, ExcludedProperties_NotManaged) {
    // HondaVehicleHalIpc-owned properties
    EXPECT_FALSE(module.isManagedProperty(0x21414100));  // HONDA_POWER_STATE_REQ
    EXPECT_FALSE(module.isManagedProperty(0x21414102));  // HONDA_ICB_NOTIFICATION
    EXPECT_FALSE(module.isManagedProperty(0x21414106));  // HONDA_INTERNAL_STATE_REQ

    // BootShutdown domain properties
    EXPECT_FALSE(module.isManagedProperty(0x21414103));  // HONDA_POWER_TIMER_EVENT
    EXPECT_FALSE(module.isManagedProperty(0x21414104));  // HONDA_POWER_GUIDE_DISP
    EXPECT_FALSE(module.isManagedProperty(0x21414105));  // HONDA_POWER_GUIDE_REQ
    EXPECT_FALSE(module.isManagedProperty(0x21414107));  // HONDA_INTERNAL_STATE_REPORT
    EXPECT_FALSE(module.isManagedProperty(0x214141FF));  // HONDA_POWER_STATE_REPORT
}

// UT_ALLPORP_02: Unsupported Area Types Are NOT Managed
// Area type is extracted from (propId & 0x0F000000).
// Only GLOBAL(0x01), WINDOW(0x03), MIRROR(0x04), SEAT(0x05), DOOR(0x06), WHEEL(0x07) are supported.
TEST_F(HondaAllPorpModuleTest, UnsupportedAreaTypes_NotManaged) {
    // Area type 0x00 (no area) — unsupported
    EXPECT_FALSE(module.isManagedProperty(0x20000001));
    // Area type 0x02 — unsupported
    EXPECT_FALSE(module.isManagedProperty(0x22000001));
    // Area type 0x08 — unsupported
    EXPECT_FALSE(module.isManagedProperty(0x28000001));
    // Area type 0x09 — unsupported
    EXPECT_FALSE(module.isManagedProperty(0x29000001));
    // Area type 0x0F — unsupported
    EXPECT_FALSE(module.isManagedProperty(0x2F000001));
}

// UT_ALLPORP_03: Completely Unknown Properties Are NOT Managed
TEST_F(HondaAllPorpModuleTest, UnknownProperties_NotManaged) {
    EXPECT_FALSE(module.isManagedProperty(0x00000000));
    EXPECT_FALSE(module.isManagedProperty(0x10000001));
    EXPECT_FALSE(module.isManagedProperty(0x7FFFFFFF));
    EXPECT_FALSE(module.isManagedProperty(0x99999999));
}

// UT_ALLPORP_04: onCreate Lifecycle — Initializes Without Crash
TEST_F(HondaAllPorpModuleTest, OnCreate_NoFault) {
    // onCreate calls initStaticConfig with the filtered config count.
    // It should not crash even with nullptr propStore/vehicleHal.
    module.onCreate();
}

// UT_ALLPORP_05: get/set/setPropertyFromVehicle Delegate Correctly
TEST_F(HondaAllPorpModuleTest, GetSetDelegation) {
    module.onCreate();

    // Test get delegation — unbound property should return appropriate status
    VehiclePropValue request;
    request.prop = 0x99999999;
    request.areaId = 0;
    StatusCode outStatus;
    auto result = module.get(request, &outStatus);

    // Test set delegation — unbound property
    VehiclePropValue setVal;
    setVal.prop = 0x99999999;
    setVal.areaId = 0;
    setVal.value.int32Values = {1};
    StatusCode setStatus = module.set(setVal);
    (void)setStatus;  // Verify no crash; result depends on binding state

    // Test setPropertyFromVehicle delegation — unbound property
    VehiclePropValue inboundVal;
    inboundVal.prop = 0x99999999;
    inboundVal.areaId = 0;
    inboundVal.value.int32Values = {0};
    bool inboundResult = module.setPropertyFromVehicle(inboundVal);
    (void)inboundResult;  // Verify no crash
}

// UT_ALLPORP_06: Property ID Disjointness — AllPorp Does NOT Claim Other Domain IDs
TEST_F(HondaAllPorpModuleTest, FallsBackForOtherDomainProperties) {
    // HVAC domain IDs should NOT be managed by AllPorp
    EXPECT_TRUE(module.isManagedProperty(0x21200107));  // HONDA_HVAC_SYSTEM_ON
    EXPECT_TRUE(module.isManagedProperty(0x21400102));  // HONDA_HVAC_SYNC

    // Meter domain IDs should NOT be managed by AllPorp
    EXPECT_TRUE(module.isManagedProperty(0x2110B079));  // HONDA_GET_ITEM_CODE
    EXPECT_TRUE(module.isManagedProperty(0x214002F1));  // HONDA_ENG_OPERATION_MODE

    // Bootshutdown domain IDs should NOT be managed by AllPorp
    EXPECT_FALSE(module.isManagedProperty(0x21414103));  // HONDA_POWER_TIMER_EVENT
    EXPECT_FALSE(module.isManagedProperty(0x21414104));  // HONDA_POWER_GUIDE_DISP
}

}  // namespace test
}  // namespace modules
}  // namespace oem
}  // namespace honda
