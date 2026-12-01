/*
 * Copyright (c) Honda Motor Co., Ltd. / KPIT Technologies
 *
 * Unit tests for HondaRuleRegistry (ASPICE SWE.4)
 */
#include <gtest/gtest.h>
#include <honda/oem/modules/HondaRuleRegistry.h>
#include <cstdlib>

namespace honda {
namespace oem {
namespace modules {
namespace test {

class HondaRuleRegistryTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Clean up environment variables for test rule IDs
        unsetenv("HONDA_VHAL_RULE_R02_ENABLED");
        unsetenv("HONDA_VHAL_RULE_R03_ENABLED");
        unsetenv("HONDA_VHAL_RULE_R04_ENABLED");
        unsetenv("HONDA_VHAL_RULE_TEST_ENABLED");
    }

    void TearDown() override {
        unsetenv("HONDA_VHAL_RULE_R02_ENABLED");
        unsetenv("HONDA_VHAL_RULE_R03_ENABLED");
        unsetenv("HONDA_VHAL_RULE_R04_ENABLED");
        unsetenv("HONDA_VHAL_RULE_TEST_ENABLED");
    }
};

// UT_RULE_01: Unset rule defaults to enabled (true)
TEST_F(HondaRuleRegistryTest, DefaultState_ReturnsTrue) {
    HondaRuleRegistry& registry = HondaRuleRegistry::instance();
    EXPECT_TRUE(registry.isRuleEnabled("R02"));
    EXPECT_TRUE(registry.isRuleEnabled("R03"));
    EXPECT_TRUE(registry.isRuleEnabled("NON_EXISTENT_RULE"));
}

// UT_RULE_02: Test falsey environment variable values
TEST_F(HondaRuleRegistryTest, EnvironmentVariable_FalseyValues) {
    HondaRuleRegistry& registry = HondaRuleRegistry::instance();

    const char* falseyValues[] = {"0", "false", "FALSE", "off", "OFF", "no", "NO"};
    for (const char* val : falseyValues) {
        setenv("HONDA_VHAL_RULE_R03_ENABLED", val, 1);
        EXPECT_FALSE(registry.isRuleEnabled("R03")) << "Failed for falsey value: " << val;
    }
}

// UT_RULE_03: Test truthy environment variable values
TEST_F(HondaRuleRegistryTest, EnvironmentVariable_TruthyValues) {
    HondaRuleRegistry& registry = HondaRuleRegistry::instance();

    const char* truthyValues[] = {"1", "true", "TRUE", "on", "ON", "yes", "YES", "custom", ""};
    for (const char* val : truthyValues) {
        setenv("HONDA_VHAL_RULE_R03_ENABLED", val, 1);
        EXPECT_TRUE(registry.isRuleEnabled("R03")) << "Failed for truthy value: " << val;
    }
}

// UT_RULE_04: Test Macro expansion HONDA_IF_RULE_ENABLED
TEST_F(HondaRuleRegistryTest, Macro_HONDA_IF_RULE_ENABLED) {
    setenv("HONDA_VHAL_RULE_R04_ENABLED", "0", 1);

    bool executedIf = false;
    HONDA_IF_RULE_ENABLED("R04") {
        executedIf = true;
    }
    EXPECT_FALSE(executedIf);

    setenv("HONDA_VHAL_RULE_R04_ENABLED", "1", 1);
    HONDA_IF_RULE_ENABLED("R04") {
        executedIf = true;
    }
    EXPECT_TRUE(executedIf);
}

}  // namespace test
}  // namespace modules
}  // namespace oem
}  // namespace honda
