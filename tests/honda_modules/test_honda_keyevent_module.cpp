/*
 * Copyright (c) Honda Motor Co., Ltd. / KPIT Technologies
 *
 * Unit tests for HondaKeyeventModule (ASPICE SWE.4)
 */
#include <gtest/gtest.h>
#include "../keyevent/HondaKeyeventModule.h"

namespace honda {
namespace oem {
namespace modules {
namespace test {

class TestableHondaKeyeventModule : public HondaKeyeventModule {
public:
    TestableHondaKeyeventModule() : HondaKeyeventModule(nullptr, nullptr) {}
    using HondaModuleBase::binding;
};

class HondaKeyeventModuleTest : public ::testing::Test {
protected:
    TestableHondaKeyeventModule module;
};

// UT_KEYEVENT_01: Name and property ownership boundaries
TEST_F(HondaKeyeventModuleTest, NameAndManagedPropertyBoundaries) {
    EXPECT_EQ(module.getName(), "honda_keyevent");
    EXPECT_TRUE(module.isManagedProperty(0x21201081));
    EXPECT_TRUE(module.isManagedProperty(0x21411080));
    EXPECT_TRUE(module.isManagedProperty(0x21411080));
    EXPECT_FALSE(module.isManagedProperty(0x00000000));
    EXPECT_FALSE(module.isManagedProperty(0x7F001234));
}

// UT_KEYEVENT_02: Lifecycle seeds generated bindings
TEST_F(HondaKeyeventModuleTest, OnCreateSeedsDomainBindings) {
    EXPECT_EQ(module.binding(0x21411080), nullptr);
    module.onCreate();

    const HondaBinding* binding = module.binding(0x21411080);
    ASSERT_NE(binding, nullptr);
    EXPECT_EQ(binding->propId, 0x21411080);
    EXPECT_EQ(module.binding(0x7F001234), nullptr);
}

// UT_KEYEVENT_03: Public APIs reject unknown properties
TEST_F(HondaKeyeventModuleTest, PublicApisRejectUnknownProperty) {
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

// UT_KEYEVENT_04: Managed reads are gated before vehicle data arrives
TEST_F(HondaKeyeventModuleTest, ManagedReadIsUnavailableBeforeVehicleDataArrives) {
    module.onCreate();
    VehiclePropValue request{};
    request.prop = 0x21411080;
    request.areaId = 0;
    StatusCode status = StatusCode::OK;

    EXPECT_EQ(module.get(request, &status), nullptr);
    EXPECT_EQ(status, StatusCode::NOT_AVAILABLE);
}

}  // namespace test
}  // namespace modules
}  // namespace oem
}  // namespace honda
