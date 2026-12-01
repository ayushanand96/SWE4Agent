/*
 * Copyright (c) Honda Motor Co., Ltd. / KPIT Technologies
 *
 * Unit tests for HondaHvacModule (ASPICE SWE.4)
 */
#include <gtest/gtest.h>
#include "../hvac/HondaHvacModule.h"
//#include "HondaHvacModule.h"

namespace honda {
namespace oem {
namespace modules {
namespace test {

// Expose protected methods for direct unit testing
class TestableHondaHvacModule : public HondaHvacModule {
public:
    TestableHondaHvacModule() : HondaHvacModule(nullptr, nullptr) {}
    ~TestableHondaHvacModule() override = default;

    using HondaModuleBase::seedBindings;
    using HondaModuleBase::binding;
    using HondaModuleBase::setStatus;
    using HondaModuleBase::getStatus;
    using HondaModuleBase::handleGet;
    using HondaModuleBase::handleSet;
    using HondaModuleBase::handleInbound;
    using HondaModuleBase::applyValueTable;
    using HondaModuleBase::rawFromMeaning;
    using HondaModuleBase::clampToRange;
};

class HondaHvacModuleTest : public ::testing::Test {
protected:
    TestableHondaHvacModule module;
};

// UT_HVAC_01: Module Name Verification
TEST_F(HondaHvacModuleTest, ModuleName) {
    EXPECT_EQ(module.getName(), "honda_hvac");
}

// UT_HVAC_02: Managed Property Binary Search — Boundary Value Analysis
TEST_F(HondaHvacModuleTest, ManagedProperties_BoundaryValues) {
    // Managed IDs — first and last in the sorted kManagedIds array
    EXPECT_TRUE(module.isManagedProperty(0x21200107));  // HONDA_HVAC_SYSTEM_ON (lowest)
    EXPECT_TRUE(module.isManagedProperty(0x21705421));  // HONDA_HVAC_SET_DEICER_SW (highest)

    // Intermediate managed IDs
    EXPECT_TRUE(module.isManagedProperty(0x21200108));  // HONDA_HVAC_SILENTMODE
    EXPECT_TRUE(module.isManagedProperty(0x21400102));  // HONDA_HVAC_SYNC
    EXPECT_TRUE(module.isManagedProperty(0x21400104));  // HONDA_HVAC_AC_ON
    EXPECT_TRUE(module.isManagedProperty(0x21400105));  // HONDA_HVAC_RECIRC
    EXPECT_TRUE(module.isManagedProperty(0x21410100));  // HONDA_HVAC_FAN_SPEED
    EXPECT_TRUE(module.isManagedProperty(0x21705400));  // HONDA_CUSTOMIZE_HVAC_AUTOCLIMATE_DR

    // Boundary — just below lowest and just above highest
    EXPECT_FALSE(module.isManagedProperty(0x21200106));
    EXPECT_FALSE(module.isManagedProperty(0x7FFFFFFF));

    // IDs from other domains — must NOT be managed
    EXPECT_FALSE(module.isManagedProperty(0x00000000));  // zero
    EXPECT_FALSE(module.isManagedProperty(0x21414103));  // bootshutdown domain
    EXPECT_FALSE(module.isManagedProperty(0x2110B079));  // meter domain
    EXPECT_FALSE(module.isManagedProperty(0x7FFFFFFF));  // out of range
}

// UT_HVAC_03: onCreate Lifecycle — Bindings Seeded
TEST_F(HondaHvacModuleTest, OnCreate_BindingsSeeded) {
    // Before onCreate, bindings should not exist for HVAC properties
    EXPECT_EQ(module.binding(0x21200107), nullptr);

    module.onCreate();

    // After onCreate, bindings should be seeded for known HVAC properties
    const HondaBinding* b = module.binding(0x21200107);  // HONDA_HVAC_SYSTEM_ON
    ASSERT_NE(b, nullptr);
    EXPECT_EQ(b->propId, 0x21200107);

    const HondaBinding* b2 = module.binding(0x21400102);  // HONDA_HVAC_SYNC
    ASSERT_NE(b2, nullptr);
    EXPECT_EQ(b2->propId, 0x21400102);

    // Unknown property should still return nullptr
    EXPECT_EQ(module.binding(0x99999999), nullptr);
}

// UT_HVAC_04: Status Management — State Transitions
TEST_F(HondaHvacModuleTest, StatusManagement) {
    int32_t propId = 0x21200107;
    int32_t areaId = 0;

    // Initial status is NOT_INITIALIZED
    EXPECT_EQ(module.getStatus(propId, areaId), PropStatus::NOT_INITIALIZED);

    // Transition to AVAILABLE
    module.setStatus(propId, areaId, PropStatus::AVAILABLE);
    EXPECT_EQ(module.getStatus(propId, areaId), PropStatus::AVAILABLE);

    // Transition to UNAVAILABLE
    module.setStatus(propId, areaId, PropStatus::UNAVAILABLE);
    EXPECT_EQ(module.getStatus(propId, areaId), PropStatus::UNAVAILABLE);

    // Transition to ERROR_COMM
    module.setStatus(propId, areaId, PropStatus::ERROR_COMM);
    EXPECT_EQ(module.getStatus(propId, areaId), PropStatus::ERROR_COMM);
}

// UT_HVAC_05: handleGet — Status Gating
TEST_F(HondaHvacModuleTest, HandleGet_StatusGating) {
    module.onCreate();

    VehiclePropValue request;
    request.prop = 0x21200107;  // HONDA_HVAC_SYSTEM_ON
    request.areaId = 0;
    StatusCode outStatus;

    // Before any CAN update, status is NOT_INITIALIZED → should return NOT_AVAILABLE
    auto result = module.handleGet(request, &outStatus);
    EXPECT_EQ(outStatus, StatusCode::NOT_AVAILABLE);

    // The host/integration test fixture has no property store.  AVAILABLE
    // therefore reaches the cache lookup but still returns NOT_AVAILABLE.
    module.setStatus(0x21200107, 0, PropStatus::AVAILABLE);
    result = module.handleGet(request, &outStatus);
    EXPECT_EQ(outStatus, StatusCode::NOT_AVAILABLE);
}

// UT_HVAC_06: handleSet — Unbound Property Returns INVALID_ARG
TEST_F(HondaHvacModuleTest, HandleSet_UnboundProperty) {
    module.onCreate();

    VehiclePropValue value;
    value.prop = 0x99999999;  // Unknown property
    value.areaId = 0;
    value.value.int32Values = {42};

    StatusCode status = module.handleSet(value);
    EXPECT_EQ(status, StatusCode::INVALID_ARG);
}

// UT_HVAC_07: handleInbound — Unbound Property Returns False
TEST_F(HondaHvacModuleTest, HandleInbound_UnboundProperty) {
    module.onCreate();

    VehiclePropValue value;
    value.prop = 0x99999999;  // Unknown property
    value.areaId = 0;
    value.value.int32Values = {1};

    EXPECT_FALSE(module.handleInbound(value));
}

// Exercise the generated module's public delegation methods as well as the
// shared base helpers.  Invalid input is intentionally used: it reaches the
// delegation line without requiring a CAN encoder or a property store.
TEST_F(HondaHvacModuleTest, PublicApiRejectsUnknownProperty) {
    VehiclePropValue value{};
    value.prop = 0x7F001234;
    value.areaId = 0;
    value.value.int32Values = {1};
    StatusCode getStatus = StatusCode::OK;

    EXPECT_EQ(module.get(value, &getStatus), nullptr);
    EXPECT_EQ(getStatus, StatusCode::INVALID_ARG);
    EXPECT_EQ(module.set(value), StatusCode::INVALID_ARG);
    EXPECT_FALSE(module.setPropertyFromVehicle(value));
}

// UT_HVAC_08: Power State Transitions — SET_UNAVAILABLE Behavior
TEST_F(HondaHvacModuleTest, PowerStateTransitions) {
    module.onCreate();

    // Seed a binding with SET_UNAVAILABLE power behavior for testing
    HondaBinding testBinding = {
        0xAA0001, "TEST_POWER_PROP", 1.0f, 0.0f,
        nullptr, 0,
        nullptr, 0,
        false, 0, 0,
        0,
        Transport::CAN_SIGNAL, {false, 0, 0, 0},
        PowerBehavior::SET_UNAVAILABLE,
        ErrorAction::DISCARD, ErrorAction::UNKNOWN, ErrorAction::UNKNOWN
    };
    module.seedBindings(&testBinding, 1);

    // Set property as AVAILABLE
    module.setStatus(0xAA0001, 0, PropStatus::AVAILABLE);
    EXPECT_EQ(module.getStatus(0xAA0001, 0), PropStatus::AVAILABLE);

    // Transition to low power → SET_UNAVAILABLE properties should become UNAVAILABLE
    module.onPowerStateChanged(false);
    EXPECT_EQ(module.getStatus(0xAA0001, 0), PropStatus::UNAVAILABLE);

    // Transition back to full power → should re-initialize
    module.onPowerStateChanged(true);
    EXPECT_EQ(module.getStatus(0xAA0001, 0), PropStatus::NOT_INITIALIZED);
}

// UT_HVAC_09: Reset All Properties
TEST_F(HondaHvacModuleTest, ResetAllProperties) {
    module.onCreate();

    // Seed a test binding with an initial value
    HondaBinding testBinding = {
        0xBB0001, "TEST_RESET_PROP", 1.0f, 0.0f,
        nullptr, 0,
        nullptr, 0,
        false, 0, 0,
        42,
        Transport::CAN_SIGNAL, {false, 0, 0, 0},
        PowerBehavior::USE_INITIAL_VALUE,
        ErrorAction::DISCARD, ErrorAction::UNKNOWN, ErrorAction::UNKNOWN
    };
    module.seedBindings(&testBinding, 1);

    // Advance status to AVAILABLE
    module.setStatus(0xBB0001, 0, PropStatus::AVAILABLE);
    EXPECT_EQ(module.getStatus(0xBB0001, 0), PropStatus::AVAILABLE);

    // Reset should bring status back to NOT_INITIALIZED
    module.resetAllProperties();
    EXPECT_EQ(module.getStatus(0xBB0001, 0), PropStatus::NOT_INITIALIZED);
}

}  // namespace test
}  // namespace modules
}  // namespace oem
}  // namespace honda
