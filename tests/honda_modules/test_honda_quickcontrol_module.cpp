/*
 * Copyright (c) Honda Motor Co., Ltd. / KPIT Technologies
 *
 * Unit tests for HondaQuickcontrolModule (ASPICE SWE.4)
 */
#include <gtest/gtest.h>
#include "../quickcontrol/HondaQuickcontrolModule.h"

namespace honda {
namespace oem {
namespace modules {
namespace test {

class TestableHondaQuickcontrolModule : public HondaQuickcontrolModule {
public:
    TestableHondaQuickcontrolModule() : HondaQuickcontrolModule(nullptr, nullptr) {}
    using HondaModuleBase::binding;
};

class HondaQuickcontrolModuleTest : public ::testing::Test {
protected:
    TestableHondaQuickcontrolModule module;
};

// UT_QUICKCONTROL_01: Name and property ownership boundaries
TEST_F(HondaQuickcontrolModuleTest, NameAndManagedPropertyBoundaries) {
    EXPECT_EQ(module.getName(), "honda_quickcontrol");
    EXPECT_TRUE(module.isManagedProperty(0x21405700));
    EXPECT_TRUE(module.isManagedProperty(0x21415701));
    EXPECT_TRUE(module.isManagedProperty(0x2FF59C52));
    EXPECT_FALSE(module.isManagedProperty(0x00000000));
    EXPECT_FALSE(module.isManagedProperty(0x7F001234));
}

// UT_QUICKCONTROL_02: Lifecycle seeds generated bindings
TEST_F(HondaQuickcontrolModuleTest, OnCreateSeedsDomainBindings) {
    EXPECT_EQ(module.binding(0x21415701), nullptr);
    module.onCreate();

    const HondaBinding* binding = module.binding(0x21415701);
    ASSERT_NE(binding, nullptr);
    EXPECT_EQ(binding->propId, 0x21415701);
    EXPECT_EQ(module.binding(0x7F001234), nullptr);
}

// UT_QUICKCONTROL_03: Public APIs reject unknown properties
TEST_F(HondaQuickcontrolModuleTest, PublicApisRejectUnknownProperty) {
    module.onCreate();
    VehiclePropValue value{};
    value.prop = 0x7F001234;
    value.areaId = 0;
    value.value.int32Values = {1};
    StatusCode status = StatusCode::OK;

    EXPECT_EQ(module.get(value, &status), nullptr);
    EXPECT_EQ(status, StatusCode::INVALID_ARG);
    EXPECT_EQ(module.set(value), StatusCode::INVALID_ARG);
    EXPECT_FALSE(module.setPropertyFromVehicle(value));
}

// UT_QUICKCONTROL_04: Managed reads are gated before vehicle data arrives
TEST_F(HondaQuickcontrolModuleTest, ManagedReadIsUnavailableBeforeVehicleDataArrives) {
    module.onCreate();
    VehiclePropValue request{};
    request.prop = 0x21415701;
    request.areaId = 0;
    StatusCode status = StatusCode::OK;

    EXPECT_EQ(module.get(request, &status), nullptr);
    EXPECT_EQ(status, StatusCode::NOT_AVAILABLE);
}

}  // namespace test
}  // namespace modules
}  // namespace oem
}  // namespace honda
