/*
 * Copyright (c) Honda Motor Co., Ltd. / KPIT Technologies
 *
 * Unit tests for HondaBcmModule (ASPICE SWE.4)
 */
#include <gtest/gtest.h>
#include "../bcm/HondaBcmModule.h"

namespace honda {
namespace oem {
namespace modules {
namespace test {

class TestableHondaBcmModule : public HondaBcmModule {
public:
    TestableHondaBcmModule() : HondaBcmModule(nullptr, nullptr) {}
    using HondaModuleBase::binding;
};

class HondaBcmModuleTest : public ::testing::Test {
protected:
    TestableHondaBcmModule module;
};

// UT_BCM_01: Name and property ownership boundaries
TEST_F(HondaBcmModuleTest, NameAndManagedPropertyBoundaries) {
    EXPECT_EQ(module.getName(), "honda_bcm");
    EXPECT_TRUE(module.isManagedProperty(0x2120A006));
    EXPECT_TRUE(module.isManagedProperty(0x21409019));
    EXPECT_TRUE(module.isManagedProperty(0x2FF3E341));
    EXPECT_FALSE(module.isManagedProperty(0x00000000));
    EXPECT_FALSE(module.isManagedProperty(0x7F001234));
}

// UT_BCM_02: Lifecycle seeds generated bindings
TEST_F(HondaBcmModuleTest, OnCreateSeedsDomainBindings) {
    EXPECT_EQ(module.binding(0x21409019), nullptr);
    module.onCreate();

    const HondaBinding* binding = module.binding(0x21409019);
    ASSERT_NE(binding, nullptr);
    EXPECT_EQ(binding->propId, 0x21409019);
    EXPECT_EQ(module.binding(0x7F001234), nullptr);
}

// UT_BCM_03: Public APIs reject unknown properties
TEST_F(HondaBcmModuleTest, PublicApisRejectUnknownProperty) {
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

// UT_BCM_04: Managed reads are gated before vehicle data arrives
TEST_F(HondaBcmModuleTest, ManagedReadIsUnavailableBeforeVehicleDataArrives) {
    module.onCreate();
    VehiclePropValue request{};
    request.prop = 0x21409019;
    request.areaId = 0;
    StatusCode status = StatusCode::OK;

    EXPECT_EQ(module.get(request, &status), nullptr);
    EXPECT_EQ(status, StatusCode::NOT_AVAILABLE);
}

}  // namespace test
}  // namespace modules
}  // namespace oem
}  // namespace honda
