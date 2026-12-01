/*
 * Copyright (c) Honda Motor Co., Ltd. / KPIT Technologies
 *
 * Unit tests for HondaModuleBase (ASPICE SWE.4)
 */
#include <gtest/gtest.h>
#include <honda/oem/modules/HondaModuleBase.h>

namespace honda {
namespace oem {
namespace modules {
namespace test {

// Test implementation of HondaModuleBase
class TestHondaModule : public HondaModuleBase {
public:
    TestHondaModule() : HondaModuleBase(nullptr, nullptr) {}
    ~TestHondaModule() override = default;

    std::string getName() const override { return "test_honda_module"; }
    bool isManagedProperty(int32_t propId) override {
        return propId == 0x1111;
    }
    void onCreate() override {}

    // Expose protected methods for direct unit testing
    using HondaModuleBase::seedBindings;
    using HondaModuleBase::binding;
    using HondaModuleBase::applyValueTable;
    using HondaModuleBase::rawFromMeaning;
    using HondaModuleBase::checkDependency;
    using HondaModuleBase::clampToRange;
    using HondaModuleBase::setStatus;
    using HondaModuleBase::getStatus;
    using HondaModuleBase::handleSet;
    using HondaModuleBase::handleInbound;
    using HondaModuleBase::handleGet;
    using HondaModuleBase::logTag;
    using HondaModuleBase::logSpecOutputs;

    StatusCode transmitResult = StatusCode::OK;
    StatusCode gccResult = StatusCode::OK;
    StatusCode ipcResult = StatusCode::OK;
    StatusCode writeResult = StatusCode::OK;
    bool powerAllowed = true;
    bool peerReadable = false;
    int32_t peerValue = 0;
    VehiclePropValue lastTransmitted{};
    VehiclePropValue lastWritten{};
    int transmitCalls = 0;
    int gccCalls = 0;
    int ipcCalls = 0;
    int writeCalls = 0;

protected:
    StatusCode transmit(const VehiclePropValue& value) override {
        lastTransmitted = value;
        ++transmitCalls;
        return transmitResult;
    }
    StatusCode transmitGcc(const VehiclePropValue& value) override {
        lastTransmitted = value;
        ++gccCalls;
        return gccResult;
    }
    StatusCode routeViaIpc(const VehiclePropValue& value) override {
        lastTransmitted = value;
        ++ipcCalls;
        return ipcResult;
    }
    StatusCode writeAndNotify(const VehiclePropValue& value) override {
        lastWritten = value;
        ++writeCalls;
        return writeResult;
    }
    bool readPeer(int32_t, int32_t, int32_t* value) const override {
        if (!peerReadable) return false;
        *value = peerValue;
        return true;
    }
    bool gateByPower(const HondaBinding&) const override { return powerAllowed; }
};

class HondaModuleBaseTest : public ::testing::Test {
protected:
    TestHondaModule module;
};

// This variant deliberately uses the host VehiclePropertyStore stub and the
// real default seam implementations.  The recording TestHondaModule above is
// used for pipeline assertions; this class covers the platform-adapter bodies.
class PlatformSeamHondaModule : public HondaModuleBase {
public:
    explicit PlatformSeamHondaModule(::honda::oem::VehiclePropertyStore* store)
        : HondaModuleBase(store, nullptr) {}
    std::string getName() const override { return "platform_seam_module"; }
    bool isManagedProperty(int32_t) override { return true; }
    void onCreate() override {}

    using HondaModuleBase::armConfirmationTimer;
    using HondaModuleBase::gateByPower;
    using HondaModuleBase::handleGet;
    using HondaModuleBase::readPeer;
    using HondaModuleBase::routeViaIpc;
    using HondaModuleBase::setStatus;
    using HondaModuleBase::transmit;
    using HondaModuleBase::transmitGcc;
    using HondaModuleBase::writeAndNotify;
};

// UT_BASE_01: Seed Bindings and Binary Lookup
TEST_F(HondaModuleBaseTest, SeedBindingsAndLookup) {
    HondaBinding bindings[] = {
        {0x1001, "PROP_1001", 1.0f, 0.0f,
 nullptr, 0,
 nullptr, 0,
 false, 0, 0,
 0,
 Transport::CAN_SIGNAL,
 {false, 0, 0, 0},
 PowerBehavior::NO_ACTION,
 ErrorAction::DISCARD,
 ErrorAction::UNKNOWN,
 ErrorAction::UNKNOWN},

        {0x1002, "PROP_1002", 1.0f, 0.0f,
 nullptr, 0,
 nullptr, 0,
 true, 0, 100,
 10,
 Transport::IPC_OTHER,
 {false, 0, 0, 0},
 PowerBehavior::SET_UNAVAILABLE,
 ErrorAction::USE_INITIAL_VALUE,
 ErrorAction::UNKNOWN,
 ErrorAction::UNKNOWN}

    };

    module.seedBindings(bindings, 2);

    const HondaBinding* b1 = module.binding(0x1001);
    ASSERT_NE(b1, nullptr);
    EXPECT_EQ(b1->propId, 0x1001);
    EXPECT_EQ(b1->transport, Transport::CAN_SIGNAL);

    const HondaBinding* b2 = module.binding(0x1002);
    ASSERT_NE(b2, nullptr);
    EXPECT_EQ(b2->propId, 0x1002);

    EXPECT_EQ(module.binding(0x9999), nullptr);
}

// UT_BASE_02: Value Table Translation (Raw -> Meaning)
TEST_F(HondaModuleBaseTest, ApplyValueTable) {
    ValueTableEntry valueEntries[] = {
        {0x00, 10},  // Raw 0 -> Meaning 10
        {0x01, 20},  // Raw 1 -> Meaning 20
        {0x02, 30}   // Raw 2 -> Meaning 30
    };

    HondaBinding bindingTable = {
         0x1003, "PROP_1003", 1.0f, 0.0f,
         valueEntries, 3,             // valueTable, valueTableCount
         nullptr, 0,                 // logOutputs, logOutputCount
         false, 0, 0,                // hasRange, minValue, maxValue
         0,                          // initialValue
        Transport::CAN_SIGNAL,
        {false, 0, 0, 0},           // dependency
        PowerBehavior::NO_ACTION,
        ErrorAction::DISCARD,
        ErrorAction::UNKNOWN,
        ErrorAction::UNKNOWN
    };

    int32_t meaning = 0;
    // Valid mappings
    EXPECT_TRUE(module.applyValueTable(bindingTable, 0x00, &meaning));
    EXPECT_EQ(meaning, 10);

    EXPECT_TRUE(module.applyValueTable(bindingTable, 0x02, &meaning));
    EXPECT_EQ(meaning, 30);

    // Out of range raw value
    EXPECT_FALSE(module.applyValueTable(bindingTable, 0xFF, &meaning));

    // Pass-through when valueTable is nullptr
    HondaBinding passThroughBinding = {
        0x1004, "PROP_1004", 1.0f, 0.0f,
    nullptr, 0,
    nullptr, 0,
    false, 0, 0,
    0,
    Transport::CAN_SIGNAL,
    {false, 0, 0, 0},
    PowerBehavior::NO_ACTION,
    ErrorAction::DISCARD,
    ErrorAction::UNKNOWN,
    ErrorAction::UNKNOWN
    };
    EXPECT_TRUE(module.applyValueTable(passThroughBinding, 42, &meaning));
    EXPECT_EQ(meaning, 42);
}

// UT_BASE_03: Value Table Reverse Translation (Meaning -> Raw)
TEST_F(HondaModuleBaseTest, RawFromMeaning) {
    ValueTableEntry valueEntries[] = {
        {0x00, 10},
        {0x01, 20}
    };

    HondaBinding bindingTable = {
       0x1003, "PROP_1003", 1.0f, 0.0f,
    valueEntries, 2,
    nullptr, 0,
    false, 0, 0,
    0,
    Transport::CAN_SIGNAL,
    {false, 0, 0, 0},
    PowerBehavior::NO_ACTION,
    ErrorAction::DISCARD,
    ErrorAction::UNKNOWN,
    ErrorAction::UNKNOWN
    };

    int32_t raw = 0;
    EXPECT_TRUE(module.rawFromMeaning(bindingTable, 10, &raw));
    EXPECT_EQ(raw, 0x00);

    EXPECT_TRUE(module.rawFromMeaning(bindingTable, 20, &raw));
    EXPECT_EQ(raw, 0x01);

    // Unmapped meaning
    EXPECT_FALSE(module.rawFromMeaning(bindingTable, 999, &raw));
}

// UT_BASE_04: Boundary Value Analysis for Range Clamping
TEST_F(HondaModuleBaseTest, ClampToRange_BoundaryValueAnalysis) {
    HondaBinding bindingWithRange = {
       0x1005, "PROP_1005", 1.0f, 0.0f,
    nullptr, 0,             // valueTable, valueTableCount
    nullptr, 0,             // logOutputs, logOutputCount
    true, 10, 100,          // hasRange, minValue, maxValue
    50,                     // initialValue
    Transport::CAN_SIGNAL,
    {false, 0, 0, 0},       // dependency
    PowerBehavior::NO_ACTION,
    ErrorAction::DISCARD,
    ErrorAction::UNKNOWN,
    ErrorAction::UNKNOWN
    };

    int32_t val1 = 5;  // Below min
    EXPECT_TRUE(module.clampToRange(bindingWithRange, &val1));
    EXPECT_EQ(val1, 10);

    int32_t val2 = 150;  // Above max
    EXPECT_TRUE(module.clampToRange(bindingWithRange, &val2));
    EXPECT_EQ(val2, 100);

    int32_t val3 = 50;  // Nominal inside range
    EXPECT_FALSE(module.clampToRange(bindingWithRange, &val3));
    EXPECT_EQ(val3, 50);

    // No range binding
    HondaBinding bindingNoRange = {
         0x1006, "PROP_1006", 1.0f, 0.0f,
         nullptr, 0,             // valueTable, valueTableCount
         nullptr, 0,             // logOutputs, logOutputCount
         false, 0, 0,            // hasRange, minValue, maxValue
         50,                     // initialValue
         Transport::CAN_SIGNAL,
         {false, 0, 0, 0},       // dependency
         PowerBehavior::NO_ACTION,
         ErrorAction::DISCARD,
         ErrorAction::UNKNOWN,
         ErrorAction::UNKNOWN
    };
    int32_t val4 = 9999;
    EXPECT_FALSE(module.clampToRange(bindingNoRange, &val4));
    EXPECT_EQ(val4, 9999);
}

// UT_BASE_05: Status Management
TEST_F(HondaModuleBaseTest, StatusManagement) {
    int32_t propId = 0x2001;
    int32_t areaId = 1;

    EXPECT_EQ(module.getStatus(propId, areaId), PropStatus::NOT_INITIALIZED);

    module.setStatus(propId, areaId, PropStatus::AVAILABLE);
    EXPECT_EQ(module.getStatus(propId, areaId), PropStatus::AVAILABLE);

    module.setStatus(propId, areaId, PropStatus::UNAVAILABLE);
    EXPECT_EQ(module.getStatus(propId, areaId), PropStatus::UNAVAILABLE);
}

TEST_F(HondaModuleBaseTest, SetRoutesMapsAndClampsThroughPlatformSeams) {
    ValueTableEntry table[] = {{10, 100}, {20, 200}};
    HondaBinding bindings[] = {
        {0x3001, "CAN", 1.0f, 0.0f, table, 2, nullptr, 0, true, 100, 200,
         100, Transport::CAN_SIGNAL, {false, 0, 0, 0}, PowerBehavior::NO_ACTION,
         ErrorAction::DISCARD, ErrorAction::UNKNOWN, ErrorAction::UNKNOWN},
        {0x3002, "GCC", 1.0f, 0.0f, nullptr, 0, nullptr, 0, false, 0, 0,
         0, Transport::SETTING_GCC, {false, 0, 0, 0}, PowerBehavior::NO_ACTION,
         ErrorAction::DISCARD, ErrorAction::UNKNOWN, ErrorAction::UNKNOWN},
        {0x3003, "IPC", 1.0f, 0.0f, nullptr, 0, nullptr, 0, false, 0, 0,
         0, Transport::IPC_OTHER, {false, 0, 0, 0}, PowerBehavior::NO_ACTION,
         ErrorAction::DISCARD, ErrorAction::UNKNOWN, ErrorAction::UNKNOWN},
    };
    module.seedBindings(bindings, 3);

    VehiclePropValue value{};
    value.prop = 0x3001;
    value.value.int32Values = {999};  // R08 clamp then meaning -> raw.
    EXPECT_EQ(module.handleSet(value), StatusCode::OK);
    EXPECT_EQ(module.transmitCalls, 1);
    EXPECT_EQ(module.lastTransmitted.value.int32Values[0], 20);

    value.prop = 0x3002;
    value.value.int32Values = {17};
    EXPECT_EQ(module.handleSet(value), StatusCode::OK);
    EXPECT_EQ(module.gccCalls, 1);
    value.prop = 0x3003;
    EXPECT_EQ(module.handleSet(value), StatusCode::OK);
    EXPECT_EQ(module.ipcCalls, 1);

    value.prop = 0x3001;
    value.value.int32Values = {123};
    EXPECT_EQ(module.handleSet(value), StatusCode::INVALID_ARG);
    value.value.int32Values.clear();
    EXPECT_EQ(module.handleSet(value), StatusCode::INVALID_ARG);
}

TEST_F(HondaModuleBaseTest, SetHonoursPowerAndDependencyGates) {
    HondaBinding binding = {0x3101, "DEPENDENT", 1.0f, 0.0f, nullptr, 0, nullptr, 0,
        false, 0, 0, 0, Transport::CAN_SIGNAL, {true, 0x4444, 2, 7},
        PowerBehavior::NO_ACTION, ErrorAction::DISCARD, ErrorAction::UNKNOWN,
        ErrorAction::UNKNOWN};
    module.seedBindings(&binding, 1);
    VehiclePropValue value{};
    value.prop = binding.propId;
    value.value.int32Values = {5};
    module.powerAllowed = false;
    EXPECT_EQ(module.handleSet(value), StatusCode::NOT_AVAILABLE);
    module.powerAllowed = true;
    module.peerReadable = true;
    module.peerValue = 6;
    EXPECT_EQ(module.handleSet(value), StatusCode::NOT_AVAILABLE);
    module.peerValue = 7;
    EXPECT_EQ(module.handleSet(value), StatusCode::OK);
    // An unreadable peer deliberately fails open during boot.
    module.peerReadable = false;
    EXPECT_EQ(module.handleSet(value), StatusCode::OK);
}

TEST_F(HondaModuleBaseTest, InboundMapsValuesAndHandlesAllErrorActions) {
    ValueTableEntry table[] = {{1, 101}};
    HondaBinding bindings[] = {
        {0x3201, "VALID", 1, 0, table, 1, nullptr, 0, false, 0, 0, 9,
         Transport::CAN_SIGNAL, {false, 0, 0, 0}, PowerBehavior::NO_ACTION,
         ErrorAction::DISCARD, ErrorAction::UNKNOWN, ErrorAction::UNKNOWN},
        {0x3202, "SEED", 1, 0, table, 1, nullptr, 0, false, 0, 0, 42,
         Transport::CAN_SIGNAL, {false, 0, 0, 0}, PowerBehavior::NO_ACTION,
         ErrorAction::USE_INITIAL_VALUE, ErrorAction::UNKNOWN, ErrorAction::UNKNOWN},
        {0x3203, "ERROR", 1, 0, table, 1, nullptr, 0, false, 0, 0, 0,
         Transport::CAN_SIGNAL, {false, 0, 0, 0}, PowerBehavior::NO_ACTION,
         ErrorAction::REJECT_WITH_ERROR, ErrorAction::UNKNOWN, ErrorAction::UNKNOWN},
    };
    module.seedBindings(bindings, 3);
    VehiclePropValue value{};
    value.prop = 0x3201;
    value.areaId = 4;
    value.value.int32Values = {1};
    EXPECT_TRUE(module.handleInbound(value));
    EXPECT_EQ(module.lastWritten.value.int32Values[0], 101);
    EXPECT_EQ(module.getStatus(value.prop, 4), PropStatus::AVAILABLE);

    value.prop = 0x3202;
    value.value.int32Values = {99};
    EXPECT_TRUE(module.handleInbound(value));
    EXPECT_EQ(module.lastWritten.value.int32Values[0], 42);
    EXPECT_EQ(module.getStatus(value.prop, 4), PropStatus::AVAILABLE);
    value.prop = 0x3203;
    EXPECT_FALSE(module.handleInbound(value));
    EXPECT_EQ(module.getStatus(value.prop, 4), PropStatus::ERROR_COMM);
    value.prop = 0x3201;
    value.value.int32Values.clear();
    EXPECT_FALSE(module.handleInbound(value));
}

TEST_F(HondaModuleBaseTest, PowerResetAndLoggingBookkeeping) {
    HondaBinding bindings[] = {
        {0x3301, "OFF_ON", 1, 0, nullptr, 0, nullptr, 0, false, 0, 0, 11,
         Transport::CAN_SIGNAL, {false, 0, 0, 0}, PowerBehavior::SET_UNAVAILABLE,
         ErrorAction::DISCARD, ErrorAction::UNKNOWN, ErrorAction::UNKNOWN},
        {0x3302, "SEED_ON", 1, 0, nullptr, 0, nullptr, 0, false, 0, 0, 22,
         Transport::CAN_SIGNAL, {false, 0, 0, 0}, PowerBehavior::USE_INITIAL_VALUE,
         ErrorAction::DISCARD, ErrorAction::UNKNOWN, ErrorAction::UNKNOWN},
    };
    EXPECT_EQ(std::string(module.logTag()), "honda_vhal");
    module.seedBindings(bindings, 2);
    EXPECT_EQ(std::string(module.logTag()), "test_honda_module");
    module.setStatus(0x3301, 0, PropStatus::AVAILABLE);
    module.onPowerStateChanged(false);
    EXPECT_EQ(module.getStatus(0x3301, 0), PropStatus::UNAVAILABLE);
    module.onPowerStateChanged(true);
    EXPECT_EQ(module.getStatus(0x3301, 0), PropStatus::NOT_INITIALIZED);
    EXPECT_EQ(module.lastWritten.prop, 0x3302);
    EXPECT_EQ(module.lastWritten.value.int32Values[0], 22);
    module.resetAllProperties();
    EXPECT_EQ(module.getStatus(0x3301, 0), PropStatus::NOT_INITIALIZED);
    EXPECT_EQ(module.getStatus(0x3302, 0), PropStatus::NOT_INITIALIZED);
}

TEST_F(HondaModuleBaseTest, SpecLoggingHandlesEmptyShortUnsignedAndRepeatedRows) {
    LogOutput rows[] = {
        {"signed=%d", 0, false},
        {"unsigned=%u", 1, true},
        {nullptr, 0, false},
        {"missing=%d", 3, false},
    };
    HondaBinding binding{};
    binding.propId = 0x3401;
    binding.logOutputs = rows;
    binding.logOutputCount = 4;

    // No rows is a valid no-op; the remaining calls cover the signed and
    // unsigned formatting paths, short vectors, on-change gate and TLS gate.
    HondaBinding noRows{};
    module.logSpecOutputs(noRows, 0, {});
    module.logSpecOutputs(binding, 2, { -1, 42 });
    module.logSpecOutputs(binding, 2, { -1, 42 });
    module.logSpecOutputs(binding, 2, { 3, 43 });

    // A separate property has fresh on-change state but renders the same
    // text, exercising the thread-local duplicate-message suppression.
    HondaBinding sameMessage = binding;
    sameMessage.propId = 0x3402;
    sameMessage.logOutputs = rows;
    sameMessage.logOutputCount = 1;
    module.logSpecOutputs(sameMessage, 2, {3});
}

TEST_F(HondaModuleBaseTest, DefaultPlatformSeamsUseTheHostStoreSafely) {
    ::honda::oem::VehiclePropertyStore store;
    PlatformSeamHondaModule seam(&store);
    VehiclePropValue value{};
    value.prop = 0x3501;
    value.value.int32Values = {8};
    int32_t peer = 0;
    HondaBinding binding{};

    EXPECT_TRUE(seam.gateByPower(binding));
    EXPECT_EQ(seam.transmit(value), StatusCode::OK);
    EXPECT_EQ(seam.transmitGcc(value), StatusCode::OK);
    EXPECT_EQ(seam.writeAndNotify(value), StatusCode::OK);
    EXPECT_EQ(seam.routeViaIpc(value), StatusCode::OK);
    EXPECT_FALSE(seam.readPeer(value.prop, 0, &peer));
    seam.armConfirmationTimer(value.prop, 0, 1, [] {});
}

}  // namespace test
}  // namespace modules
}  // namespace oem
}  // namespace honda
