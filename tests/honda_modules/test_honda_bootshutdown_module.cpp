/*
 * Copyright (c) Honda Motor Co., Ltd. / KPIT Technologies
 *
 * Unit tests for HondaBootshutdownModule (ASPICE SWE.4)
 */
#include <gtest/gtest.h>
//#include "HondaBootshutdownModule.h"
#include "../bootshutdown/HondaBootshutdownModule.h"

namespace honda {
namespace oem {
namespace modules {
namespace test {

class HondaBootshutdownModuleTest : public ::testing::Test {
protected:
    void SetUp() override {}
};

// UT_BOOT_01: Binary Search Managed Properties Check
TEST_F(HondaBootshutdownModuleTest, ManagedPropertiesCheck) {
    HondaBootshutdownModule module(nullptr, nullptr);

    EXPECT_EQ(module.getName(), "honda_bootshutdown");

    // Managed property IDs
    EXPECT_TRUE(module.isManagedProperty(0x21414103)); // HONDA_POWER_TIMER_EVENT
    EXPECT_TRUE(module.isManagedProperty(0x21414104)); // HONDA_POWER_GUIDE_DISP
    EXPECT_TRUE(module.isManagedProperty(0x21414105)); // HONDA_POWER_GUIDE_REQ
    EXPECT_TRUE(module.isManagedProperty(0x21414107)); // HONDA_INTERNAL_STATE_REPORT

    // Unmanaged property IDs
    EXPECT_FALSE(module.isManagedProperty(0x10000000));
    EXPECT_FALSE(module.isManagedProperty(0x21414106));
    EXPECT_FALSE(module.isManagedProperty(0x00000000));
}

// UT_BOOT_02: Test Initial Power Timer Event Publishing Failure when Instance is Null
TEST_F(HondaBootshutdownModuleTest, PublishInitialPowerTimerEvent_NullInstance) {
    // Before creating instance
    EXPECT_FALSE(HondaBootshutdownModule::publishInitialPowerTimerEvent());
}

// UT_BOOT_03: Test Initial Power Timer Event Publishing when Instance Exists
TEST_F(HondaBootshutdownModuleTest, PublishInitialPowerTimerEvent_WithInstance) {
    HondaBootshutdownModule module(nullptr, nullptr);
    module.onCreate();

    // Host stub accepts writeAndNotify, returning true
    EXPECT_TRUE(HondaBootshutdownModule::publishInitialPowerTimerEvent());
}

TEST_F(HondaBootshutdownModuleTest, PublicApiRejectsAnUnmanagedProperty) {
    HondaBootshutdownModule module(nullptr, nullptr);
    VehiclePropValue value{};
    value.prop = 0x7F001236;
    value.value.int32Values = {1};
    StatusCode status = StatusCode::OK;

    EXPECT_EQ(module.get(value, &status), nullptr);
    EXPECT_EQ(status, StatusCode::INVALID_ARG);
    EXPECT_EQ(module.set(value), StatusCode::INVALID_ARG);
    EXPECT_FALSE(module.setPropertyFromVehicle(value));
}

}  // namespace test
}  // namespace modules
}  // namespace oem
}  // namespace honda
