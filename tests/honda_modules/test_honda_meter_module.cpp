/*
 * Copyright (c) Honda Motor Co., Ltd. / KPIT Technologies
 *
 * Unit tests for HondaMeterModule (ASPICE SWE.4)
 */
#include <gtest/gtest.h>
//#include "HondaMeterModule.h"
#include "../meter/HondaMeterModule.h"

namespace honda {
namespace oem {
namespace modules {
namespace test {

// Expose protected methods for direct unit testing
class TestableHondaMeterModule : public HondaMeterModule {
public:
    TestableHondaMeterModule() : HondaMeterModule(nullptr, nullptr) {}
    ~TestableHondaMeterModule() override = default;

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

class HondaMeterModuleTest : public ::testing::Test {
protected:
    TestableHondaMeterModule module;
};

// UT_METER_01: Module Name Verification
TEST_F(HondaMeterModuleTest, ModuleName) {
    EXPECT_EQ(module.getName(), "honda_meter");
}

// UT_METER_02: Managed Property Binary Search — Boundary Value Analysis
// kManagedIds is sorted and includes standard Android meter properties.
TEST_F(HondaMeterModuleTest, ManagedProperties_BoundaryValues) {
    // First element in kManagedIds
    EXPECT_TRUE(module.isManagedProperty(0x2110B079));  // PERF_ODOMETER (lowest)
    // Last element in kManagedIds
    EXPECT_TRUE(module.isManagedProperty(0x2640A21A));  // HONDA_DOOR_POS (highest)

    // Intermediate managed IDs
    EXPECT_TRUE(module.isManagedProperty(0x21200308));  // HONDA_HUD_INFO
    EXPECT_TRUE(module.isManagedProperty(0x21200401));  // HONDA_IDS_RES_ANSBACK_SET
    EXPECT_TRUE(module.isManagedProperty(0x214002F1));  // HONDA_ENG_OPERATION_MODE
    EXPECT_TRUE(module.isManagedProperty(0x21400702));  // HONDA_ILLUMI_AID_ENABLE
    EXPECT_TRUE(module.isManagedProperty(0x21409003));  // HONDA_ENGINE_ATMOSPHERIC_PRESSURE
    EXPECT_TRUE(module.isManagedProperty(0x214002F2));  // HONDA_ENG_DISP_SOC_SEG

    // Boundary — one below lowest and one above highest
    EXPECT_FALSE(module.isManagedProperty(0x2110B078));
    EXPECT_FALSE(module.isManagedProperty(0x2640A21B));

    // IDs from other domains — must NOT be managed by meter
    EXPECT_FALSE(module.isManagedProperty(0x00000000));  // zero
    EXPECT_FALSE(module.isManagedProperty(0x21200107));  // HVAC domain
    EXPECT_FALSE(module.isManagedProperty(0x21414103));  // bootshutdown domain
    EXPECT_FALSE(module.isManagedProperty(0x7FFFFFFF));  // out of range
}

// UT_METER_03: onCreate Lifecycle — Bindings Seeded
TEST_F(HondaMeterModuleTest, OnCreate_BindingsSeeded) {
    // Before onCreate, bindings should not exist
    EXPECT_EQ(module.binding(0x2110B079), nullptr);
    EXPECT_EQ(module.binding(0x214002F1), nullptr);

    module.onCreate();

    // After onCreate, bindings should be seeded for meter properties
    const HondaBinding* b1 = module.binding(0x2110B079);  // HONDA_GET_ITEM_CODE
    ASSERT_NE(b1, nullptr);
    EXPECT_EQ(b1->propId, 0x2110B079);

    const HondaBinding* b2 = module.binding(0x214002F1);  // HONDA_ENG_OPERATION_MODE
    ASSERT_NE(b2, nullptr);
    EXPECT_EQ(b2->propId, 0x214002F1);
    // This property has a value table (kVt_HONDA_ENG_OPERATION_MODE)
    EXPECT_NE(b2->valueTable, nullptr);
    EXPECT_GT(b2->valueTableCount, 0u);

    // Unknown property still returns nullptr
    EXPECT_EQ(module.binding(0x99999999), nullptr);
}

// UT_METER_04: Status Management — State Transitions
TEST_F(HondaMeterModuleTest, StatusManagement) {
    int32_t propId = 0x214002F1;  // HONDA_ENG_OPERATION_MODE
    int32_t areaId = 0;

    // Default status is NOT_INITIALIZED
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

    // Transition to ERROR_DEVICE
    module.setStatus(propId, areaId, PropStatus::ERROR_DEVICE);
    EXPECT_EQ(module.getStatus(propId, areaId), PropStatus::ERROR_DEVICE);
}

// UT_METER_05: handleGet — Status Gating
TEST_F(HondaMeterModuleTest, HandleGet_StatusGating) {
    module.onCreate();

    VehiclePropValue request;
    request.prop = 0x21200308;  // HONDA_HUD_INFO (READ property)
    request.areaId = 0;
    StatusCode outStatus;

    // Status is NOT_INITIALIZED → should return NOT_AVAILABLE
    auto result = module.handleGet(request, &outStatus);
    EXPECT_EQ(outStatus, StatusCode::NOT_AVAILABLE);

    // No VehiclePropertyStore is supplied by this isolated test fixture, so
    // the cache lookup remains unavailable even after the status gate opens.
    module.setStatus(0x21200308, 0, PropStatus::AVAILABLE);
    result = module.handleGet(request, &outStatus);
    EXPECT_EQ(outStatus, StatusCode::NOT_AVAILABLE);

    // Set status to ERROR_COMM → should return NOT_AVAILABLE
    module.setStatus(0x21200308, 0, PropStatus::ERROR_COMM);
    result = module.handleGet(request, &outStatus);
    EXPECT_EQ(outStatus, StatusCode::NOT_AVAILABLE);
}

// UT_METER_06: handleSet — Unbound Property Returns INVALID_ARG
TEST_F(HondaMeterModuleTest, HandleSet_UnboundProperty) {
    module.onCreate();

    VehiclePropValue value;
    value.prop = 0x99999999;  // Unknown property
    value.areaId = 0;
    value.value.int32Values = {1};

    StatusCode status = module.handleSet(value);
    EXPECT_EQ(status, StatusCode::INVALID_ARG);
}

// UT_METER_07: handleInbound — Unbound Property Returns False
TEST_F(HondaMeterModuleTest, HandleInbound_UnboundProperty) {
    module.onCreate();

    VehiclePropValue value;
    value.prop = 0x99999999;  // Unknown property
    value.areaId = 0;
    value.value.int32Values = {0};

    EXPECT_FALSE(module.handleInbound(value));
}

TEST_F(HondaMeterModuleTest, PublicApiRejectsUnknownProperty) {
    VehiclePropValue value{};
    value.prop = 0x7F001235;
    value.areaId = 0;
    value.value.int32Values = {1};
    StatusCode getStatus = StatusCode::OK;

    EXPECT_EQ(module.get(value, &getStatus), nullptr);
    EXPECT_EQ(getStatus, StatusCode::INVALID_ARG);
    EXPECT_EQ(module.set(value), StatusCode::INVALID_ARG);
    EXPECT_FALSE(module.setPropertyFromVehicle(value));
}

// UT_METER_08: Power State Transitions
TEST_F(HondaMeterModuleTest, PowerStateTransitions) {
    module.onCreate();

    // Seed a test binding with SET_UNAVAILABLE power behavior
    HondaBinding testBinding = {
        0xCC0001, "TEST_METER_POWER", 1.0f, 0.0f,
        nullptr, 0,
        nullptr, 0,
        false, 0, 0,
        0,
        Transport::CAN_SIGNAL, {false, 0, 0, 0},
        PowerBehavior::SET_UNAVAILABLE,
        ErrorAction::DISCARD, ErrorAction::UNKNOWN, ErrorAction::UNKNOWN
    };
    module.seedBindings(&testBinding, 1);

    // Mark as AVAILABLE
    module.setStatus(0xCC0001, 0, PropStatus::AVAILABLE);
    EXPECT_EQ(module.getStatus(0xCC0001, 0), PropStatus::AVAILABLE);

    // Transition to low power → SET_UNAVAILABLE properties become UNAVAILABLE
    module.onPowerStateChanged(false);
    EXPECT_EQ(module.getStatus(0xCC0001, 0), PropStatus::UNAVAILABLE);

    // Transition back to full power → should re-initialize
    module.onPowerStateChanged(true);
    EXPECT_EQ(module.getStatus(0xCC0001, 0), PropStatus::NOT_INITIALIZED);
}

// UT_METER_09: Reset All Properties
TEST_F(HondaMeterModuleTest, ResetAllProperties) {
    module.onCreate();

    // Seed a test binding with initial value and USE_INITIAL_VALUE behavior
    HondaBinding testBinding = {
        0xDD0001, "TEST_METER_RESET", 1.0f, 0.0f,
        nullptr, 0,
        nullptr, 0,
        false, 0, 0,
        99,
        Transport::CAN_SIGNAL, {false, 0, 0, 0},
        PowerBehavior::USE_INITIAL_VALUE,
        ErrorAction::DISCARD, ErrorAction::UNKNOWN, ErrorAction::UNKNOWN
    };
    module.seedBindings(&testBinding, 1);

    // Set status to AVAILABLE
    module.setStatus(0xDD0001, 0, PropStatus::AVAILABLE);
    EXPECT_EQ(module.getStatus(0xDD0001, 0), PropStatus::AVAILABLE);

    // Reset → status should return to NOT_INITIALIZED
    module.resetAllProperties();
    EXPECT_EQ(module.getStatus(0xDD0001, 0), PropStatus::NOT_INITIALIZED);
}

}  // namespace test
}  // namespace modules
}  // namespace oem
}  // namespace honda
