/*
 * Copyright (c) Honda Motor Co., Ltd. / KPIT Technologies
 *
 * Unit tests for HondaPowerDispatcher (ASPICE SWE.4)
 */
#include <gtest/gtest.h>
#include <honda/oem/modules/HondaPowerDispatcher.h>
#include <honda/oem/modules/HondaModuleBase.h>

namespace honda {
namespace oem {
namespace modules {
namespace test {

// Concrete stub module for testing dispatcher registration and callbacks
class MockHondaModule : public HondaModuleBase {
public:
    MockHondaModule() : HondaModuleBase(nullptr, nullptr) {}
    ~MockHondaModule() override = default;

    std::string getName() const override { return "mock_honda_module"; }
    bool isManagedProperty(int32_t /*propId*/) override { return false; }
    void onCreate() override {}

    void onPowerStateChanged(bool fullPower) override {
        lastFullPowerState = fullPower;
        powerStateChangeCount++;
    }

    void resetAllProperties() override {
        resetCount++;
    }

    bool lastFullPowerState = false;
    int powerStateChangeCount = 0;
    int resetCount = 0;
};

class HondaPowerDispatcherTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Ensure dispatcher starts in a clean state if any modules remain
    }
};

// UT_PWR_01: Singleton Instance
TEST_F(HondaPowerDispatcherTest, SingletonInstance) {
    HondaPowerDispatcher& inst1 = HondaPowerDispatcher::instance();
    HondaPowerDispatcher& inst2 = HondaPowerDispatcher::instance();
    EXPECT_EQ(&inst1, &inst2);
}

// UT_PWR_02: Module Registration Lifecycle & Count
TEST_F(HondaPowerDispatcherTest, RegistrationLifecycle) {
    HondaPowerDispatcher& dispatcher = HondaPowerDispatcher::instance();
    std::size_t initialCount = dispatcher.registeredCount();

    // Test registering nullptr
    dispatcher.registerModule(nullptr);
    EXPECT_EQ(dispatcher.registeredCount(), initialCount);

    {
        MockHondaModule module1;
        // HondaModuleBase ctor registers module automatically
        EXPECT_EQ(dispatcher.registeredCount(), initialCount + 1);

        MockHondaModule module2;
        EXPECT_EQ(dispatcher.registeredCount(), initialCount + 2);
    }
    // dtor automatically unregisters module
    EXPECT_EQ(dispatcher.registeredCount(), initialCount);
}

// UT_PWR_03: Equivalence partitioning for isFullPower mapping
TEST_F(HondaPowerDispatcherTest, IsFullPower_StateMapping) {
    EXPECT_TRUE(HondaPowerDispatcher::isFullPower(PowerMode::FULL_OPERATION));
    EXPECT_TRUE(HondaPowerDispatcher::isFullPower(PowerMode::IDLE));
    EXPECT_TRUE(HondaPowerDispatcher::isFullPower(PowerMode::INVALID));
    EXPECT_FALSE(HondaPowerDispatcher::isFullPower(PowerMode::SUSPEND_TO_RAM));
    EXPECT_FALSE(HondaPowerDispatcher::isFullPower(PowerMode::DEEP_SLEEP));
}

// UT_PWR_04: Power Mode Fan-out Dispatch
TEST_F(HondaPowerDispatcherTest, DispatchPowerMode_FanOut) {
    HondaPowerDispatcher& dispatcher = HondaPowerDispatcher::instance();

    MockHondaModule module1;
    MockHondaModule module2;

    dispatcher.dispatchPowerMode(PowerMode::SUSPEND_TO_RAM);
    EXPECT_FALSE(module1.lastFullPowerState);
    EXPECT_FALSE(module2.lastFullPowerState);

    dispatcher.dispatchPowerMode(PowerMode::FULL_OPERATION);
    EXPECT_TRUE(module1.lastFullPowerState);
    EXPECT_TRUE(module2.lastFullPowerState);
    EXPECT_EQ(module1.powerStateChangeCount, 2);
    EXPECT_EQ(module2.powerStateChangeCount, 2);
}

// UT_PWR_05: Reset Fan-out Dispatch
TEST_F(HondaPowerDispatcherTest, DispatchReset_FanOut) {
    HondaPowerDispatcher& dispatcher = HondaPowerDispatcher::instance();

    MockHondaModule module1;
    MockHondaModule module2;

    dispatcher.dispatchReset();
    EXPECT_EQ(module1.resetCount, 1);
    EXPECT_EQ(module2.resetCount, 1);
}

}  // namespace test
}  // namespace modules
}  // namespace oem
}  // namespace honda
