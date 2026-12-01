/*
 * Copyright (c) Honda Motor Co., Ltd. / KPIT Technologies
 *
 * Unit tests for HondaCoreModule (ASPICE SWE.4)
 */
#include <gtest/gtest.h>
#include "../core/HondaCoreModule.h"

namespace honda {
namespace oem {
namespace modules {
namespace test {

class TestableHondaCoreModule : public HondaCoreModule {
public:
    TestableHondaCoreModule() : HondaCoreModule(nullptr, nullptr) {}
    using HondaModuleBase::binding;
};

class HondaCoreModuleTest : public ::testing::Test {
protected:
    TestableHondaCoreModule module;
};

// UT_CORE_01: Name and property ownership boundaries
TEST_F(HondaCoreModuleTest, NameAndManagedPropertyBoundaries) {
    EXPECT_EQ(module.getName(), "honda_core");
    EXPECT_TRUE(module.isManagedProperty(0x2F8326B4));
    EXPECT_TRUE(module.isManagedProperty(0x2FA9DE66));
    EXPECT_TRUE(module.isManagedProperty(0x2FFE24DD));
    EXPECT_FALSE(module.isManagedProperty(0x00000000));
    EXPECT_FALSE(module.isManagedProperty(0x7F001234));
}

// UT_CORE_02: Lifecycle seeds generated bindings
TEST_F(HondaCoreModuleTest, OnCreateSeedsDomainBindings) {
    EXPECT_EQ(module.binding(0x2FA9DE66), nullptr);
    module.onCreate();

    const HondaBinding* binding = module.binding(0x2FA9DE66);
    ASSERT_NE(binding, nullptr);
    EXPECT_EQ(binding->propId, 0x2FA9DE66);
    EXPECT_EQ(module.binding(0x7F001234), nullptr);
}

// UT_CORE_03: Public APIs reject unknown properties
TEST_F(HondaCoreModuleTest, PublicApisRejectUnknownProperty) {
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

// UT_CORE_04: Managed reads are gated before vehicle data arrives
TEST_F(HondaCoreModuleTest, ManagedReadIsUnavailableBeforeVehicleDataArrives) {
    module.onCreate();
    VehiclePropValue request{};
    request.prop = 0x2FA9DE66;
    request.areaId = 0;
    StatusCode status = StatusCode::OK;

    EXPECT_EQ(module.get(request, &status), nullptr);
    EXPECT_EQ(status, StatusCode::NOT_AVAILABLE);
}

}  // namespace test
}  // namespace modules
}  // namespace oem
}  // namespace honda
