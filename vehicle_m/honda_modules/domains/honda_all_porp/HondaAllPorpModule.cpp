#include "HondaAllPorpModule.h"

#include "DefaultConfigHondaAllPorp.h"

#include <log/log.h>

#include <cstdint>
#include <unordered_set>
#include <vector>

namespace honda::oem::modules {
namespace {

    // HAPPI Common, "Generic Property for SomeIp": a property whose low
    // half is 0xF000-0xFFFF is a STRING relayed by VehicleCore.
    bool isGenericSomeIp(const int32_t propId) {
        return (static_cast<uint32_t>(propId) & 0xFFFFU) >= 0xF000U;
    }

    static bool isExcludedFromHondaAllPorp(const int32_t propId) {
        switch (static_cast<uint32_t>(propId)) {
            // HondaVehicleHalIpc-owned properties.
            // These were already handled by IPC before honda_all_porp was added.
            case 0x21414100:  // HONDA_POWER_STATE_REQ
            case 0x21414102:  // HONDA_ICB_NOTIFICATION
            case 0x21414106:  // HONDA_INTERNAL_STATE_REQ
    
            // BootShutdown real-domain properties.
            case 0x21414103:  // HONDA_POWER_TIMER_EVENT
            case 0x21414104:  // HONDA_POWER_GUIDE_DISP
            case 0x21414105:  // HONDA_POWER_GUIDE_REQ
            case 0x21414107:  // HONDA_INTERNAL_STATE_REPORT
            case 0x214141FF:  // HONDA_POWER_STATE_REPORT
                return true;
    
            default:
                return false;
        }
    }

static bool isSupportedAaosAreaType(const int32_t propId) {
    const int32_t areaType = propId & 0x0F000000;

    switch (areaType) {
        case 0x01000000:  // GLOBAL
        case 0x03000000:  // WINDOW
        case 0x04000000:  // MIRROR
        case 0x05000000:  // SEAT
        case 0x06000000:  // DOOR
        case 0x07000000:  // WHEEL
            return true;

        default:
            return false;
    }
}

static std::vector<::honda::oem::ConfigDeclaration> makeSupportedHondaConfigs(
        const ::honda::oem::ConfigDeclaration* configs,
        const std::size_t count) {
    std::vector<::honda::oem::ConfigDeclaration> filtered;
    filtered.reserve(count);

    for (std::size_t i = 0; i < count; ++i) {
        const int32_t propId = configs[i].config.prop;
        const int32_t areaType = propId & 0x0F000000;

        if (isExcludedFromHondaAllPorp(propId)) {
            ALOGE("HONDA_ALL_PROP_FILTER: Skipping prop 0x%08x because it is owned by HondaVehicleHalIpc",
                  static_cast<uint32_t>(propId));
            continue;
        }

        if (!isSupportedAaosAreaType(propId)) {
            ALOGE("HONDA_ALL_PROP_FILTER: Skipping prop 0x%08x unsupported AAOS area 0x%08x",
                  static_cast<uint32_t>(propId),
                  static_cast<uint32_t>(areaType));
            continue;
        }

        filtered.push_back(configs[i]);
    }

    return filtered;
}

static const std::vector<::honda::oem::ConfigDeclaration>& supportedAllPorpConfigs() {
    static const std::vector<::honda::oem::ConfigDeclaration> kSupportedAllPorpConfigs =
            makeSupportedHondaConfigs(kHondaConfigAllPorp, kHondaConfigAllPorpCount);

    return kSupportedAllPorpConfigs;
}

}  // namespace

HondaAllPorpModule::HondaAllPorpModule(
    ::honda::oem::VehiclePropertyStore* propStore,
    ::honda::oem::IVehicleHardware* vehicleHal)
    : HondaModuleBase(propStore, vehicleHal) {}

    bool HondaAllPorpModule::isManagedProperty(const int32_t propId) {
        static const std::unordered_set<int32_t> kManagedProps = [] {
            std::unordered_set<int32_t> props;
    
            const auto& configs = supportedAllPorpConfigs();
            props.reserve(configs.size());
    
            for (const auto& cfg : configs) {
                props.insert(cfg.config.prop);
            }
    
            return props;
        }();
    
        return kManagedProps.find(propId) != kManagedProps.end();
    }

void HondaAllPorpModule::onCreate() {
    ALOGE("HONDA_ALL_PROP_CHECK: HondaAllPorpModule::onCreate ENTER");

    const auto& kSupportedAllPorpConfigs = supportedAllPorpConfigs();

    ALOGE("HONDA_ALL_PROP_CHECK: config count before=%zu after=%zu",
          kHondaConfigAllPorpCount,
          kSupportedAllPorpConfigs.size());

    initStaticConfig(kSupportedAllPorpConfigs.data(),
                     kSupportedAllPorpConfigs.size());
    // No bindings; this caches getName() as the log tag of the spec rows.
    seedBindings(nullptr, 0U);

    ALOGE("HONDA_ALL_PROP_CHECK: initStaticConfig completed");
}

VehiclePropValuePtr HondaAllPorpModule::get(const VehiclePropValue &request,
                                            StatusCode *outStatus) {
    ALOGV("HONDA_ALL_PROP_CHECK: get prop=0x%08x",
          static_cast<uint32_t>(request.prop));

    // These properties have a ConfigDeclaration and nothing else: no
    // binding, no CAN signal, no value table. A read is the store, as
    // OemVehicleHalBase::get() answers it, and a property the store does
    // not hold is INVALID_ARG there too. handleGet() needs a binding and
    // would refuse every one of them.
    auto result = mPropStore->readValue(request);
    if (result.ok() && result.value() != nullptr) {
        if (outStatus) *outStatus = StatusCode::OK;
        return std::move(result.value());
    }
    if (outStatus) *outStatus = StatusCode::INVALID_ARG;
    return nullptr;
}

StatusCode HondaAllPorpModule::set(const VehiclePropValue &value) {
    ALOGV("HONDA_ALL_PROP_CHECK: set prop=0x%08x",
          static_cast<uint32_t>(value.prop));

    // Store and notify, as OemVehicleHalBase::set() does for a property
    // with no transport behind it. Nothing here reaches CAN. Every set
    // notifies, an unchanged value included (HAPPI Common, "Generic
    // Property for SomeIp").
    const StatusCode stored = writeAndNotify(value);
    if (stored == StatusCode::OK && isGenericSomeIp(value.prop)) {
        // HAPPI Common r26: the same line twice in a row from one thread is
        // output once.
        static thread_local std::string tlsLast;
        std::string line = "PropID:" + std::to_string(value.prop) + "(v=" +
                           value.value.stringValue + ")";
        if (line != tlsLast) {
            emitSpecLog(line.c_str());
            tlsLast = std::move(line);
        }
    }
    return stored;
}

bool HondaAllPorpModule::setPropertyFromVehicle(const VehiclePropValue &value) {
    ALOGV("HONDA_ALL_PROP_CHECK: setPropertyFromVehicle prop=0x%08x",
          static_cast<uint32_t>(value.prop));

    // Publish the decoded value as it arrives; there is no binding to
    // convert it through.
    return writeAndNotify(value) == StatusCode::OK;
}

}  // namespace honda::oem::modules
