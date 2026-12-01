/*
 * Copyright (c) Honda Motor Co., Ltd. / KPIT Technologies
 *
 * Unit tests for HondaOtherecuModule (ASPICE SWE.4)
 */
#include <gtest/gtest.h>
#include "../otherecu/HondaOtherecuModule.h"

namespace honda {
namespace oem {
namespace modules {
namespace test {

class TestableHondaOtherecuModule : public HondaOtherecuModule {
public:
    TestableHondaOtherecuModule() : HondaOtherecuModule(nullptr, nullptr) {}
    using HondaModuleBase::binding;
};

class HondaOtherecuModuleTest : public ::testing::Test {
protected:
    TestableHondaOtherecuModule module;
};

// UT_OTHERECU_01: Name and property ownership boundaries
TEST_F(HondaOtherecuModuleTest, NameAndManagedPropertyBoundaries) {
    EXPECT_EQ(module.getName(), "honda_otherecu");
    EXPECT_TRUE(module.isManagedProperty(0x21102005));
    EXPECT_TRUE(module.isManagedProperty(0x2140200A));
    EXPECT_TRUE(module.isManagedProperty(0x2FFCA01C));
    EXPECT_FALSE(module.isManagedProperty(0x00000000));
    EXPECT_FALSE(module.isManagedProperty(0x7F001234));
}

// UT_OTHERECU_02: Lifecycle seeds generated bindings
TEST_F(HondaOtherecuModuleTest, OnCreateSeedsDomainBindings) {
    EXPECT_EQ(module.binding(0x2140200A), nullptr);
    module.onCreate();

    const HondaBinding* binding = module.binding(0x2140200A);
    ASSERT_NE(binding, nullptr);
    EXPECT_EQ(binding->propId, 0x2140200A);
    EXPECT_EQ(module.binding(0x7F001234), nullptr);
}

// UT_OTHERECU_03: Public APIs reject unknown properties
TEST_F(HondaOtherecuModuleTest, PublicApisRejectUnknownProperty) {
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

// UT_OTHERECU_04: Managed reads are gated before vehicle data arrives
TEST_F(HondaOtherecuModuleTest, ManagedReadIsUnavailableBeforeVehicleDataArrives) {
    module.onCreate();
    VehiclePropValue request{};
    request.prop = 0x2140200A;
    request.areaId = 0;
    StatusCode status = StatusCode::OK;

    EXPECT_EQ(module.get(request, &status), nullptr);
    EXPECT_EQ(status, StatusCode::NOT_AVAILABLE);
}

}  // namespace test
}  // namespace modules
}  // namespace oem
}  // namespace honda
