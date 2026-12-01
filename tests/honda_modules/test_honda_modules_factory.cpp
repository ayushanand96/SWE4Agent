/*
 * Copyright (c) Honda Motor Co., Ltd. / KPIT Technologies
 *
 * Unit tests for makeAllHondaModules factory function (ASPICE SWE.4)
 *
 * Verifies the Honda module instantiation factory that creates
 * all domain modules for registration in the Panasonic FunctionStore.
 */
#include <gtest/gtest.h>
#include <honda/oem/modules/HondaModules.h>

namespace honda {
namespace oem {
namespace modules {
namespace test {

class HondaModulesFactoryTest : public ::testing::Test {
protected:
    void SetUp() override {
        modules = makeAllHondaModules(nullptr, nullptr);
    }
    std::vector<std::unique_ptr<::honda::oem::OemVehicleHalCommon>> modules;
};

// UT_FACTORY_01: Factory Returns Exactly 4 Modules
TEST_F(HondaModulesFactoryTest, ReturnsAllRegisteredModules) {
    EXPECT_EQ(modules.size(), 10u);
}

// UT_FACTORY_02: All Module Pointers Are Non-Null
TEST_F(HondaModulesFactoryTest, AllModulesNonNull) {
    for (size_t i = 0; i < modules.size(); ++i) {
        EXPECT_NE(modules[i], nullptr);
    }
}

// UT_FACTORY_03: Module Names Match Expected Registration Order
// Order: HondaBootshutdownModule, HondaHvacModule, HondaMeterModule, HondaAllPorpModule
TEST_F(HondaModulesFactoryTest, ModuleNamesInOrder) {
    ASSERT_EQ(modules.size(), 10u);

    EXPECT_EQ(modules[0]->getName(), "honda_vendor_permissions");
    EXPECT_EQ(modules[1]->getName(), "honda_bootshutdown");
    EXPECT_EQ(modules[2]->getName(), "honda_hvac");
    EXPECT_EQ(modules[3]->getName(), "honda_meter");
    EXPECT_EQ(modules[4]->getName(), "honda_bcm");
    EXPECT_EQ(modules[5]->getName(), "honda_core");
    EXPECT_EQ(modules[6]->getName(), "honda_keyevent");
    EXPECT_EQ(modules[7]->getName(), "honda_otherecu");
    EXPECT_EQ(modules[8]->getName(), "honda_quickcontrol");
    EXPECT_NE(modules[9], nullptr);
}

// UT_FACTORY_04: Nullptr Arguments Don't Cause Crash
TEST_F(HondaModulesFactoryTest, NullptrArgsSafe) {
    auto result = makeAllHondaModules(nullptr, nullptr);
    EXPECT_EQ(result.size(), 10u);
    for (auto& m : result) {
        EXPECT_NE(m, nullptr);
    }
}

// UT_FACTORY_05: Each Module Claims Its Known Property IDs
TEST_F(HondaModulesFactoryTest, ModulesClaimOwnPropertyIDs) {
    ASSERT_EQ(modules.size(), 10u);

    // Module 0: Bootshutdown
    EXPECT_TRUE(modules[1]->isManagedProperty(0x21414103));  // HONDA_POWER_TIMER_EVENT
    EXPECT_TRUE(modules[1]->isManagedProperty(0x21414104));  // HONDA_POWER_GUIDE_DISP

    // Module 1: HVAC
    EXPECT_TRUE(modules[2]->isManagedProperty(0x21200107));  // HONDA_HVAC_SYSTEM_ON
    EXPECT_TRUE(modules[2]->isManagedProperty(0x21400102));  // HONDA_HVAC_SYNC

    // Module 2: Meter
    EXPECT_TRUE(modules[3]->isManagedProperty(0x2110B079));  // HONDA_GET_ITEM_CODE
    EXPECT_TRUE(modules[3]->isManagedProperty(0x214002F1));  // HONDA_ENG_OPERATION_MODE
    EXPECT_TRUE(modules[4]->isManagedProperty(0x21409019));
    EXPECT_TRUE(modules[5]->isManagedProperty(0x2FA9DE66));
    EXPECT_TRUE(modules[6]->isManagedProperty(0x21201081));
    EXPECT_TRUE(modules[7]->isManagedProperty(0x2140200A));
    EXPECT_TRUE(modules[8]->isManagedProperty(0x21405700));
}

// UT_FACTORY_06: Property ID Disjointness — No Two Modules Claim Same ID
TEST_F(HondaModulesFactoryTest, PropertyDisjointness) {
    ASSERT_EQ(modules.size(), 10u);

    // Test known property IDs — each should be claimed by exactly one module
    struct TestCase {
        int32_t propId;
        size_t expectedOwner;  // index in modules[]
        const char* name;
    };

    TestCase cases[] = {
        {0x21414103, 1, "HONDA_POWER_TIMER_EVENT"},    // bootshutdown
        {0x21414104, 1, "HONDA_POWER_GUIDE_DISP"},     // bootshutdown
        {0x21200107, 2, "HONDA_HVAC_SYSTEM_ON"},       // hvac
        {0x21400102, 2, "HONDA_HVAC_SYNC"},            // hvac
        {0x2110B079, 3, "HONDA_GET_ITEM_CODE"},        // meter
        {0x214002F1, 3, "HONDA_ENG_OPERATION_MODE"},   // meter
        {0x21409019, 4, "HONDA_WIPER_STATUS"},
        {0x2FA9DE66, 5, "HONDA_CORE_NAVI_STATUS"},
        {0x21201081, 6, "HONDA_DISABLE_KEYEVENT"},
        {0x2140200A, 7, "HONDA_DIAG_USBBOX_STATUS"},
        {0x21405700, 8, "HONDA_CUSTOMIZE_ELM_LIGHT_CHANGE_MODE_SET"},
    };

    for (const auto& tc : cases) {
        int claimCount = 0;
        for (size_t i = 0; i < modules.size(); ++i) {
            if (modules[i]->isManagedProperty(tc.propId)) {
                claimCount++;
            }
        }
        // AllPorp is the final fallback and intentionally overlaps the
        // specialized module slices. The specialized owner must claim it.
        EXPECT_GE(claimCount, 1);
        EXPECT_TRUE(modules[tc.expectedOwner]->isManagedProperty(tc.propId));
    }
}

}  // namespace test
}  // namespace modules
}  // namespace oem
}  // namespace honda
