/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2025
 *
 * OemVehicleHalHvacPlatform.cpp
 *
 * Platform HVAC HAL module – direct CAN TX/RX, no HvacService dependency.
 *
 * TX path (set):
 *   1.  mSupportedProps.count()  – validate property is ours (XML-driven)
 *   1b. ACCESS_DENIED guard      – reject writes to read-only props
 *   2.  checkParam()             – validate value range/type
 *   3.  mPropStore->writeValue() – update STORE immediately (EventMode::NEVER)
 *   4.  isCanFrameID()           – check XML TX map (proxy-aware for multi-area props)
 *   5.  ConvertVehiclePropValueToCanFrame() – proxy-remap + XML-driven encode
 *                                             TX cache updated inside this call (under lock)
 *   6.  write_CanData()          – send to vehiclehald (opc=0xFA → VIP)
 *   7.  [Note] TX cache was already updated atomically inside Step 5 while mLock held
 *   8.  doHalEvent()             – notify CarService
 *
 * RX path (SetVehicleSignal):
 *   1.  frame_id filter          – skip frames not in RX map
 *   2.  checkCanData()           – validate DLC / compare vs cache
 *   3.  isCandatamodified()      – detect changed signals (per-signal bit comparison)
 *   4.  get_signal_data_config() – look up signal descriptor from XML RX map
 *   5.  ConvertCanFrameToVehiclePropValue() – XML-driven decode (bits → typed value)
 *   6.  setVehiclePropValue()    – fill VehiclePropValue struct
 *   7.  setPropertyFromVehicle() – write STORE + doHalEvent()
 *   8.  setCanframeData()        – update RX cache for next frame comparison
 *
 * Log prefix: "Platform_HVAC" — use `grep Platform_HVAC` to trace full TX/RX flow.
 */
#define LOG_TAG "OemVehicleHalHvacPlatform"
#include <log/log.h>
#include <android-base/macros.h>
#include <VehiclePropertyStore.h>
#include "OemVehicleHalHvacPlatform.h"

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace hvac_platform {

/* ─────────────────────────────────────────────────────────────────────────────
   File-scoped helpers
   ───────────────────────────────────────────────────────────────────────────── */

/**
 * @brief Validates that a VehiclePropValue carries the correct element count
 *        for its declared VehiclePropertyType.
 * @details This function is responsible for:
 *          - Decoding the property's VehiclePropertyType from its high nibble.
 *          - Checking BOOLEAN/INT32 properties carry exactly one int32 value.
 *          - Checking INT32_VEC properties carry at least one int32 value.
 *          - Checking FLOAT properties carry exactly one float value.
 *          - Checking FLOAT_VEC properties carry at least one float value.
 *          - Rejecting (INVALID_ARG) any other/unsupported property type.
 *          This is a file-scoped helper (not a class method), so it emits its
 *          own ALOGI/ALOGW trace lines rather than relying on caller logging.
 * @param value The VehiclePropValue to validate.
 * @return StatusCode::OK if the value's element count matches its declared
 *         type; StatusCode::INVALID_ARG otherwise.
 */
static StatusCode checkPropValueType(const VehiclePropValue& value)
{
    /* Decode property type from the high nibble of prop ID */
    const VehiclePropertyType type = getPropType(value.prop);
    /* Log entry with prop ID and decoded type for tracing */
    ALOGI("Platform_HVAC [TX checkPropValueType] enter prop=0x%X type=%d",
          value.prop, static_cast<int>(type));
    /* Dispatch on property type to validate the element count */
    switch (type)
    {
        case VehiclePropertyType::BOOLEAN:
        case VehiclePropertyType::INT32:
        {
            /* Check that exactly one int32 value is present */
            const bool ok = (1U == value.value.int32Values.size());
            /* Log the BOOLEAN/INT32 size check result */
            ALOGI("Platform_HVAC [TX checkPropValueType] BOOLEAN/INT32 prop=0x%X "
                  "int32Values.size()=%zu → %s",
                  value.prop, value.value.int32Values.size(),
                  ok ? "OK" : "INVALID_ARG (expected exactly 1)");
            /* Return OK if exactly one int32 value is present */
            return ok ? StatusCode::OK : StatusCode::INVALID_ARG;
        }
        case VehiclePropertyType::INT32_VEC:
        {
            /* Check that at least one int32 value is present */
            const bool ok = (value.value.int32Values.size() >= 1U);
            /* Log the INT32_VEC size check result */
            ALOGI("Platform_HVAC [TX checkPropValueType] INT32_VEC prop=0x%X "
                  "int32Values.size()=%zu → %s",
                  value.prop, value.value.int32Values.size(),
                  ok ? "OK" : "INVALID_ARG (expected >= 1)");
            /* Return OK if at least one int32 value is present */
            return ok ? StatusCode::OK : StatusCode::INVALID_ARG;
        }
        case VehiclePropertyType::FLOAT:
        {
            /* Check that exactly one float value is present */
            const bool ok = (1U == value.value.floatValues.size());
            /* Log the FLOAT size check result */
            ALOGI("Platform_HVAC [TX checkPropValueType] FLOAT prop=0x%X "
                  "floatValues.size()=%zu → %s",
                  value.prop, value.value.floatValues.size(),
                  ok ? "OK" : "INVALID_ARG (expected exactly 1)");
            /* Return OK if exactly one float value is present */
            return ok ? StatusCode::OK : StatusCode::INVALID_ARG;
        }
        case VehiclePropertyType::FLOAT_VEC:
        {
            /* Check that at least one float value is present */
            const bool ok = (value.value.floatValues.size() >= 1U);
            /* Log the FLOAT_VEC size check result */
            ALOGI("Platform_HVAC [TX checkPropValueType] FLOAT_VEC prop=0x%X "
                  "floatValues.size()=%zu → %s",
                  value.prop, value.value.floatValues.size(),
                  ok ? "OK" : "INVALID_ARG (expected >= 1)");
            /* Return OK if at least one float value is present */
            return ok ? StatusCode::OK : StatusCode::INVALID_ARG;
        }
        default:
            /* Log warning for unsupported property type */
            ALOGW("Platform_HVAC [TX checkPropValueType] prop=0x%X type=%d UNSUPPORTED "
                  "→ INVALID_ARG",
                  value.prop, static_cast<int>(type));
            /* Return INVALID_ARG for any unsupported property type */
            return StatusCode::INVALID_ARG;
    }
}

/**
 * @brief Logs every int32 and float value carried by a VehiclePropValue.
 * @details This function is responsible for:
 *          - Iterating all entries in value.int32Values and emitting one
 *            ALOGI line per entry (prop, area, index, value, timestamp).
 *          - Iterating all entries in value.floatValues and emitting one
 *            ALOGI line per entry (prop, area, index, value, timestamp).
 *          - Using a caller-supplied prefix string to identify the call
 *            site (e.g. "[TX STEP2] value", "get result") in the log output.
 *          Used for tracing set/get/RX values throughout the TX and RX paths.
 *          File-scoped helper — not a class method.
 * @param prefix Caller-supplied string identifying the log call site.
 * @param pv The VehiclePropValue whose contents are to be logged.
 * @return None.
 */
static void printPropValueLog(const std::string& prefix,
                              const VehiclePropValue& pv)
{
    /* Iterate over all int32 values and log each entry */
    for (size_t i = 0U; i < pv.value.int32Values.size(); i++)
    {
        /* Log one int32 entry: prop, area, index, value, timestamp */
        ALOGI("Platform_HVAC %s prop=0x%X area=%d int32[%zu]=%d ts=%lld",
              prefix.c_str(), pv.prop, pv.areaId, i,
              pv.value.int32Values[i],
              static_cast<long long>(pv.timestamp));
    }
    /* Iterate over all float values and log each entry */
    for (size_t i = 0U; i < pv.value.floatValues.size(); i++)
    {
        /* Log one float entry: prop, area, index, value, timestamp */
        ALOGI("Platform_HVAC %s prop=0x%X area=%d float[%zu]=%f ts=%lld",
              prefix.c_str(), pv.prop, pv.areaId, i,
              pv.value.floatValues[i],
              static_cast<long long>(pv.timestamp));
    }
}

/* ─────────────────────────────────────────────────────────────────────────────
   Constructor / Destructor
   ───────────────────────────────────────────────────────────────────────────── */

/**
 * @brief Constructs the Platform HVAC HAL module instance.
 * @details This function is responsible for:
 *          - Forwarding propStore and vehicleHal to the OemVehicleHalCommon
 *            base class constructor.
 *          - Storing the propStore pointer in mPropStore for direct access.
 *          - Allocating a new OemVehicleHvacPlatformDataParser instance
 *            (owns XML parsing, TX/RX frame maps, and encode/decode logic).
 *          - Emitting a construction trace log.
 * @param propStore Pointer to the shared VehiclePropertyStore instance.
 * @param vehicleHal Pointer to the IVehicleHardware instance used for CAN I/O.
 * @return None (constructor).
 */
OemVehicleHalHvacPlatform::OemVehicleHalHvacPlatform(
        VehiclePropertyStore* const propStore,
        IVehicleHardware*     const vehicleHal)
    : OemVehicleHalCommon(propStore, vehicleHal),
      mPropStore(propStore),
      mDataParser(new OemVehicleHvacPlatformDataParser())
{
    /* Log successful construction of the Platform HVAC HAL instance */
    ALOGI("Platform_HVAC constructed");
}

/**
 * @brief Destroys the Platform HVAC HAL module instance.
 * @details This function is responsible for:
 *          - Emitting a destruction trace log.
 *          - Deleting the owned OemVehicleHvacPlatformDataParser instance.
 *          - Resetting mDataParser to nullptr to avoid dangling-pointer use.
 * @return None (destructor).
 */
OemVehicleHalHvacPlatform::~OemVehicleHalHvacPlatform()
{
    /* Log destruction of the Platform HVAC HAL instance */
    ALOGI("Platform_HVAC destroyed");
    /* Delete the owned data parser to release XML maps and CAN state */
    delete mDataParser;
    /* Reset pointer to nullptr to prevent dangling-pointer access */
    mDataParser = nullptr;
}

/* ─────────────────────────────────────────────────────────────────────────────
   onCreate – register configs and subscribe to CAN callbacks
   ───────────────────────────────────────────────────────────────────────────── */

/**
 * @brief Registers XML-driven HVAC properties and subscribes to CAN callbacks.
 * @details This function is responsible for:
 *          - Calling initDynamicConfig() to load and register every property
 *            defined in the XML <properties> block.
 *          - Registering callbackFunc() with OemVehicleHalCommon so this
 *            module receives every CAN frame delivered by vehiclehald.
 *          - Emitting an entry/completion trace log including the final
 *            count of registered properties.
 * @return None.
 */
void OemVehicleHalHvacPlatform::onCreate()
{
    /* Log entry to onCreate with indication that XML config is being loaded */
    ALOGI("Platform_HVAC onCreate: loading XML-driven property config");
    /* Load and register all XML-driven HVAC property configs into PropStore */
    initDynamicConfig();
    /* Register the static CAN callback trampoline with the common base layer */
    OemVehicleHalCommon::registerCallback(&OemVehicleHalHvacPlatform::callbackFunc, this);
    /* Log completion of onCreate with the final registered property count */
    ALOGI("Platform_HVAC onCreate: done — %zu props registered, CAN callback registered",
          mSupportedProps.size());
}

/**
 * @brief Registers every HVAC platform property parsed from the XML
 *        <properties> section at startup.
 * @details This function is responsible for:
 *          - Retrieving the full list of XmlPropertyConfig entries from
 *            mDataParser->getPropertyConfigs().
 *          - For each entry: inserting prop_id into mSupportedProps so the
 *            ownership/availability checks (isOwnedProperty, get, set) work.
 *          - For each entry with readonly=1: inserting prop_id into
 *            mReadOnlyProps so set() rejects writes with ACCESS_DENIED.
 *          - Calling setVehiclePropConfigFromXml() per entry to register the
 *            VehiclePropConfig with PropStore and write its initial value(s).
 *          Called once from onCreate().  No static DefaultConfigHvacPlatform.h
 *          is used — the entire property set is XML-driven.
 * @return None.
 */
void OemVehicleHalHvacPlatform::initDynamicConfig()
{
    /* Retrieve the full list of property configs from the XML <properties> block */
    const auto& propConfigs = mDataParser->getPropertyConfigs();
    /* Log the number of XML-defined properties being loaded */
    ALOGI("Platform_HVAC initDynamicConfig: loading %zu properties from XML",
          propConfigs.size());
    /* Iterate over every XML property config and register it */
    for (const auto& xpc : propConfigs)
    {
        /* Mark this property as owned by this module for routing decisions */
        mSupportedProps.insert(xpc.prop_id);
        /* If the property is read-only in XML, add it to the read-only guard set */
        if (xpc.readonly)
        {
            /* Insert into mReadOnlyProps so set() returns ACCESS_DENIED */
            mReadOnlyProps.insert(xpc.prop_id);
        }
        /* Register the VehiclePropConfig with PropStore and write initial values */
        setVehiclePropConfigFromXml(xpc);
    }
}

/**
 * @brief Translates one XmlPropertyConfig into a VehiclePropConfig, registers
 *        it with PropStore, and writes the initial value for each area.
 * @details This function is responsible for:
 *          - Mapping the XML access/changeMode strings to their
 *            VehiclePropertyAccess/VehiclePropertyChangeMode enum values.
 *          - Copying configArray (unit list, bit-mask list, etc.) from XML.
 *          - Building the VehicleAreaConfig array from the XML <area>
 *            elements, including min/max values for FLOAT vs INT32 types.
 *          - Registering the resulting VehiclePropConfig with mPropStore.
 *          - For each area: locating the matching XmlAreaConfig entry (by
 *            area_id, falling back to positional match) and writing its
 *            initial value to PropStore with EventMode::NEVER so no premature
 *            CarService callback fires during startup.
 *          - Skipping the initial-value write when: no XmlAreaConfig entry
 *            is found; the property is FLOAT and initial == 0.0; the property
 *            is INT32 and initial == 0.0 with area_id != 0; or the value is
 *            already present in PropStore (hotboot re-init guard).
 * @param xpc The XmlPropertyConfig parsed from the XML <properties> block.
 * @return None.
 */
void OemVehicleHalHvacPlatform::setVehiclePropConfigFromXml(const XmlPropertyConfig& xpc)
{
    /* Zero-initialise the VehiclePropConfig struct before populating it */
    VehiclePropConfig cfg{};
    /* Set the AOSP property ID from the XML prop_id field */
    cfg.prop = xpc.prop_id;

    /* Map access string to the VehiclePropertyAccess enum value */
    if (xpc.access == "READ")
    {
        /* READ access: property is read-only from the CarService perspective */
        cfg.access = VehiclePropertyAccess::READ;
    }
    else
    {
        /* Default to READ_WRITE access for all non-READ properties */
        cfg.access = VehiclePropertyAccess::READ_WRITE;
    }

    /* Map changeMode string to the VehiclePropertyChangeMode enum value */
    if (xpc.changeMode == "STATIC")
    {
        /* STATIC: value never changes after registration */
        cfg.changeMode = VehiclePropertyChangeMode::STATIC;
    }
    else if (xpc.changeMode == "CONTINUOUS")
    {
        /* CONTINUOUS: value updates at a regular polling interval */
        cfg.changeMode = VehiclePropertyChangeMode::CONTINUOUS;
    }
    else
    {
        /* Default to ON_CHANGE for all other changeMode strings */
        cfg.changeMode = VehiclePropertyChangeMode::ON_CHANGE;
    }

    /* Copy the configArray (e.g. unit list for TEMPERATURE_DISPLAY_UNITS) from XML */
    cfg.configArray = xpc.configArray;

    /* Build the areaConfigs array from the XML <area> elements */
    const VehiclePropertyType propType = getPropType(xpc.prop_id);
    /* If no areas are defined in XML, create a single global area with areaId=0 */
    if (xpc.areas.empty())
    {
        /* Allocate a default area config with areaId=0 for global properties */
        VehicleAreaConfig areaCfg{};
        /* Set areaId to 0 to indicate a global (non-zoned) property */
        areaCfg.areaId = 0;
        /* Append the default area config to the config */
        cfg.areaConfigs.push_back(areaCfg);
    }
    else
    {
        /* Iterate over each XML <area> element and build a VehicleAreaConfig */
        for (const auto& xa : xpc.areas)
        {
            /* Allocate a new area config for this XML area entry */
            VehicleAreaConfig areaCfg{};
            /* Set the area ID from the XML area_id field */
            areaCfg.areaId = xa.area_id;
            /* If min/max bounds are defined in XML, populate them by type */
            if (xa.has_min_max)
            {
                /* For FLOAT properties, set floating-point min/max bounds */
                if (propType == VehiclePropertyType::FLOAT)
                {
                    /* Set the minimum float value allowed for this area */
                    areaCfg.minFloatValue = xa.min_value;
                    /* Set the maximum float value allowed for this area */
                    areaCfg.maxFloatValue = xa.max_value;
                }
                else
                {
                    /* Set the minimum int32 value allowed for this area */
                    areaCfg.minInt32Value = static_cast<int32_t>(xa.min_value);
                    /* Set the maximum int32 value allowed for this area */
                    areaCfg.maxInt32Value = static_cast<int32_t>(xa.max_value);
                }
            }
            /* Append the populated area config to the property config */
            cfg.areaConfigs.push_back(areaCfg);
        }
    }

    /* Register the completed VehiclePropConfig with PropStore (token function unused) */
    const VehiclePropertyStore::TokenFunction tf = nullptr;
    /* Register the property config so PropStore accepts reads/writes for this prop */
    mPropStore->registerProperty(cfg, tf);
    /* Log successful property registration with key config attributes */
    ALOGI("Platform_HVAC setVehiclePropConfigFromXml: registered prop=0x%X "
          "access=%s changeMode=%s areas=%zu readonly=%d",
          xpc.prop_id, xpc.access.c_str(), xpc.changeMode.c_str(),
          cfg.areaConfigs.size(), xpc.readonly);

    /* Determine whether this property is global (areaId=0) or zoned */
    const bool isGlobal = isGlobalProp(xpc.prop_id);
    /* Compute the number of areas to iterate for initial value writes */
    const size_t numAreas = isGlobal ? 1U : cfg.areaConfigs.size();

    /* Iterate over each area to write its initial value to PropStore */
    for (size_t i = 0U; i < numAreas; i++)
    {
        /* Select the current area ID: 0 for global props, or from areaConfigs */
        const int32_t curArea = isGlobal ? 0 : cfg.areaConfigs[i].areaId;

        /* Find the matching XmlAreaConfig entry by area_id */
        const XmlAreaConfig* xa = nullptr;
        /* Search the XML areas list for an entry whose area_id matches curArea */
        for (const auto& a : xpc.areas)
        {
            /* Break as soon as a matching area_id entry is found */
            if (a.area_id == curArea)
            {
                xa = &a;
                break;
            }
        }
        /* Fallback: use the positional entry if no area_id match was found */
        if (!xa && i < xpc.areas.size())
        {
            /* Use the i-th XML area entry as a positional fallback */
            xa = &xpc.areas[i];
        }

        /* Allocate a VehiclePropValue to hold the initial value for this area */
        VehiclePropValue prop{};
        /* Set the property ID from the registered config */
        prop.prop   = cfg.prop;
        /* Set the area ID for this initial value write */
        prop.areaId = curArea;

        /* Populate the initial value if an XmlAreaConfig entry was found */
        if (xa != nullptr)
        {
            /* An <area> entry gives the area its initial value, 0 included:
             * an area without a stored value reads as INVALID_ARG. */
            if (propType == VehiclePropertyType::FLOAT)
            {
                /* Set the float initial value from the XML entry */
                prop.value.floatValues = {xa->initial};
            }
            else if (!xa->values.empty())
            {
                /* INT32_VEC: use the explicit values list (e.g. bitmasks for FAN_DIRECTION_AVAILABLE) */
                prop.value.int32Values = xa->values;
            }
            else
            {
                /* INT32: use the XML initial value, cast from float to int32 */
                prop.value.int32Values = {static_cast<int32_t>(xa->initial)};
            }
        }
        else
        {
            /* No area config entry found for this area — skip the initial write */
            continue;
        }

        /* Skip the write if the value is already present in PropStore (hotboot re-init guard) */
        if (mPropStore->readValue(prop).ok())
        {
            /* Value already stored — skip to avoid overwriting a live value on hotboot */
            continue;
        }

        /* Log the initial value about to be written */
        printPropValueLog("setVehiclePropConfigFromXml init", prop);
        /* Write the initial value to PropStore with EventMode::NEVER to suppress early callbacks */
        const auto result = mPropStore->writeValue(
            getValuePool()->obtain(prop), false,
            VehiclePropertyStore::EventMode::NEVER);
        /* Log an error if the initial value write failed */
        if (!result.ok())
        {
            /* Log the failure with prop ID, area ID, and error message */
            ALOGE("Platform_HVAC setVehiclePropConfigFromXml: write FAILED "
                  "prop=0x%X area=0x%X err=%s",
                  prop.prop, prop.areaId, getErrorMsg(result).c_str());
        }
    }
}

/* ─────────────────────────────────────────────────────────────────────────────
   get
   ───────────────────────────────────────────────────────────────────────────── */

/**
 * @brief Returns the current value of an HVAC property from PropStore.
 * @details This function is responsible for:
 *          - Checking whether the requested property is owned by this module
 *            (mSupportedProps); if not, setting *outStatus = NOT_AVAILABLE
 *            and returning nullptr so the VHAL framework can forward the
 *            request to the next module.
 *          - Reading the value from mPropStore when the property is owned.
 *          - Setting *outStatus = OK and logging the result when the read
 *            succeeds, or *outStatus = INVALID_ARG when it fails (e.g. a
 *            startup race before initDynamicConfig() has completed).
 * @param requestedPropValue The VehiclePropValue identifying which property
 *        (and area) is being requested.
 * @param outStatus Output parameter set to the resulting StatusCode.
 * @return A VehiclePropValuePtr holding the current value on success, or
 *         nullptr if the property is unsupported or not yet available.
 */
VehiclePropValuePtr OemVehicleHalHvacPlatform::get(
        const VehiclePropValue& requestedPropValue,
        StatusCode*             outStatus)
{
    /* Log the get request with prop ID and area ID for tracing */
    ALOGI("Platform_HVAC get prop=0x%X area=%d", requestedPropValue.prop, requestedPropValue.areaId);
    /* Initialize the output pointer to nullptr; filled by PropStore on success */
    VehiclePropValuePtr v = nullptr;

    /* Check whether this property is owned by this module */
    if (mSupportedProps.count(requestedPropValue.prop) > 0)
    {
        /* Read the current value from PropStore */
        auto result = mPropStore->readValue(requestedPropValue);
        /* Move the value out of the result if the read succeeded */
        if (result.ok())
        {
            /* Transfer ownership of the value into the output pointer */
            v = std::move(result.value());
        }
        /* Set outStatus to OK on success, or INVALID_ARG if the value was not found */
        *outStatus = (v != nullptr) ? StatusCode::OK : StatusCode::INVALID_ARG;
        /* Log the returned value if the read succeeded */
        if (v != nullptr)
        {
            /* Print all int32/float values in the result for tracing */
            printPropValueLog("get result", *v);
        }
    }
    else
    {
        /* Log that this property is not owned by this module */
        ALOGI("Platform_HVAC get: unsupported prop=0x%X", requestedPropValue.prop);
        /* Signal NOT_AVAILABLE so the framework forwards to the next module */
        *outStatus = StatusCode::NOT_AVAILABLE;
    }
    /* Return the value pointer (nullptr if unsupported or read failed) */
    return v;
}

/* ─────────────────────────────────────────────────────────────────────────────
   set – TX path
   ───────────────────────────────────────────────────────────────────────────── */

/**
 * @brief Handles a write request for an HVAC property — the full TX path.
 * @details This function is responsible for:
 *          - STEP1: verifying the property is owned by this module
 *            (mSupportedProps); returning NOT_AVAILABLE otherwise.
 *          - STEP1b: rejecting writes to properties marked readonly='1' in
 *            the XML with ACCESS_DENIED.
 *          - STEP2: validating the value's type/size via checkParam().
 *          - STEP3: writing the new value to PropStore immediately (with a
 *            generated timestamp if none was supplied) so a concurrent get()
 *            call observes it right away, using EventMode::NEVER to defer
 *            the CarService callback until STEP8.
 *          - STEP4: checking whether the property maps to a TX CAN frame via
 *            isCanFrameID(); if not, skipping straight to doHalEvent().
 *          - STEP5: encoding the value into a CAN frame via
 *            ConvertVehiclePropValueToCanFrame() (proxy-remap + bit-encode +
 *            TX cache update, all performed under lock inside that call).
 *          - STEP6: sending the encoded frame to vehiclehald via
 *            write_CanData() (opc=0xFA → VIP).
 *          - STEP7: no-op — the TX cache was already committed atomically in
 *            STEP5 while the parser lock was held.
 *          - STEP8: notifying CarService via doHalEvent() so the HVAC UI
 *            reflects the new value.
 *          - Emitting an ALOGI/ALOGE/ALOGW trace line at every step and
 *            branch so the full TX flow can be reconstructed from logcat.
 * @param propValue The VehiclePropValue supplied by the VHAL framework to write.
 * @return StatusCode::OK on success; NOT_AVAILABLE, ACCESS_DENIED,
 *         INVALID_ARG, or INTERNAL_ERROR on the corresponding failure.
 */
StatusCode OemVehicleHalHvacPlatform::set(const VehiclePropValue& propValue)
{
    /* Log entry to the TX set path with prop ID and area ID */
    ALOGI("Platform_HVAC [TX] set entry prop=0x%X area=%d", propValue.prop, propValue.areaId);

    /* ── TX STEP 1: validate property ownership ────────────────────────────────
       Only HVAC properties managed by this module are accepted.
       Any other property is forwarded to the next module (NOT_AVAILABLE). */
    /* Check whether this property ID is in the supported-props set */
    if (mSupportedProps.count(propValue.prop) == 0)
    {
        /* Log that this property is not owned by this module */
        ALOGI("Platform_HVAC [TX STEP1] prop=0x%X not owned by this module → NOT_AVAILABLE",
              propValue.prop);
        /* Return NOT_AVAILABLE so the framework routes to the next module */
        return StatusCode::NOT_AVAILABLE;
    }
    /* Log confirmation that property ownership was verified */
    ALOGI("Platform_HVAC [TX STEP1] prop=0x%X ownership confirmed", propValue.prop);

    /* ── TX STEP 1b: READ-only guard ───────────────────────────────────────────
       Props with readonly='1' in XML (e.g. HVAC_FAN_DIRECTION_AVAILABLE) cannot
       be written from outside — mReadOnlyProps is built from the XML at startup. */
    /* Check whether this property is in the read-only guard set */
    if (mReadOnlyProps.count(propValue.prop) > 0)
    {
        /* Log that the write was rejected because the property is read-only */
        ALOGW("Platform_HVAC [TX STEP1b] prop=0x%X is READ-ONLY → ACCESS_DENIED",
              propValue.prop);
        /* Return ACCESS_DENIED to block writes to read-only properties */
        return StatusCode::ACCESS_DENIED;
    }
    /* Log that the read-only guard was passed */
    ALOGI("Platform_HVAC [TX STEP1b] READ-only guard passed prop=0x%X", propValue.prop);

    /* ── TX STEP 2: validate value type and range ──────────────────────────────
       checkParam verifies the config exists in PropStore and the value vector
       has the correct size for the property type (INT32/FLOAT/BOOL etc.). */
    /* Call checkParam to validate the property config and value type/size */
    StatusCode ret = checkParam(propValue);
    /* Return immediately if the value failed validation */
    if (ret != StatusCode::OK)
    {
        /* Log the checkParam failure with prop ID and return code */
        ALOGE("Platform_HVAC [TX STEP2] checkParam FAILED prop=0x%X ret=%d",
              propValue.prop, static_cast<int>(ret));
        /* Return the error status from checkParam */
        return ret;
    }
    /* Log that checkParam passed */
    ALOGI("Platform_HVAC [TX STEP2] checkParam OK prop=0x%X", propValue.prop);
    /* Log all int32/float values in the incoming prop value for tracing */
    printPropValueLog("[TX STEP2] value", propValue);

    /* ── TX STEP 3: write to PropStore immediately ─────────────────────────────
       PropStore is updated BEFORE the CAN frame is sent so that a concurrent
       get() call sees the new value right away (matches Car module pattern).
       EventMode::NEVER prevents a premature CarService callback at this point;
       the callback is fired explicitly in STEP 8 after the CAN frame is sent. */
    /* Copy the incoming prop value so we can set a timestamp if none was provided */
    VehiclePropValue newPropValue = propValue;
    /* Generate a monotonic timestamp if the caller did not supply one */
    if (newPropValue.timestamp == 0)
    {
        /* Set timestamp using the system monotonic clock */
        newPropValue.timestamp = elapsedRealtimeNano();
    }
    /* Log the PropStore write with prop ID, area ID, and timestamp */
    ALOGI("Platform_HVAC [TX STEP3] writing to PropStore prop=0x%X area=%d ts=%lld",
          newPropValue.prop, newPropValue.areaId,
          static_cast<long long>(newPropValue.timestamp));
    /* Write the new value to PropStore using EventMode::NEVER to defer the callback */
    const auto writeResult = mPropStore->writeValue(
        getValuePool()->obtain(newPropValue), false,
        VehiclePropertyStore::EventMode::NEVER);
    /* Return INTERNAL_ERROR if the PropStore write failed */
    if (!writeResult.ok())
    {
        /* Log the PropStore write failure with the error message */
        ALOGE("Platform_HVAC [TX STEP3] PropStore write FAILED prop=0x%X err=%s",
              propValue.prop, getErrorMsg(writeResult).c_str());
        /* Return INTERNAL_ERROR to indicate an unexpected storage failure */
        return StatusCode::INTERNAL_ERROR;
    }
    /* Log successful PropStore write */
    ALOGI("Platform_HVAC [TX STEP3] PropStore write OK prop=0x%X", newPropValue.prop);

    /* ── TX STEP 4: check if property maps to a TX CAN frame ───────────────────
       isCanFrameID does a TX map lookup.  For multi-area properties (TEMPERATURE_SET,
       DEFROSTER, SEAT_TEMPERATURE, SEAT_VENTILATION) it checks proxy signal IDs
       instead of the AOSP property ID because the XML keys by per-area signal ID.
       If no TX frame exists (e.g. HVAC_TEMPERATURE_DISPLAY_UNITS) we skip CAN
       and go straight to doHalEvent so CarService read-back still works. */
    /* Check whether this property maps to a TX CAN frame in the XML TX map */
    if (!mDataParser->isCanFrameID(newPropValue.prop))
    {
        /* Log that no TX CAN frame exists for this property */
        ALOGI("Platform_HVAC [TX STEP4] prop=0x%X has no TX CAN frame → skip to doHalEvent",
              newPropValue.prop);
        /* Fire the CarService callback directly without sending a CAN frame */
        doHalEvent(newPropValue);
        /* Return OK since the store was updated and CarService was notified */
        return StatusCode::OK;
    }
    /* Log that a TX CAN frame was found and encoding will proceed */
    ALOGI("Platform_HVAC [TX STEP4] prop=0x%X has TX CAN frame → proceed to encode",
          newPropValue.prop);

    /* ── TX STEP 5: encode value into CAN frame ────────────────────────────────
       ConvertVehiclePropValueToCanFrame does three things under a single lock:
         a) Proxy-remap multi-area property to its per-area signal ID
         b) Seed the output frame from the TX cache (read-modify-write) so that
            sibling signals already in the frame are preserved
         c) Encode the new value bits at the correct bit positions
         d) Update the TX cache atomically before releasing the lock */
    /* Declare and zero-initialise the output CAN-FD frame */
    struct canfd_frame candata;
    /* Zero all bytes of the canfd_frame struct before encoding */
    (void)memset(&candata, 0x00, sizeof(canfd_frame));

    /* Log the start of CAN frame encoding with prop ID and area ID */
    ALOGI("Platform_HVAC [TX STEP5] encoding prop=0x%X area=%d to CAN frame",
          newPropValue.prop, newPropValue.areaId);
    /* Encode the VehiclePropValue into a CAN-FD frame (proxy-remap + bit-encode + cache update) */
    ret = mDataParser->ConvertVehiclePropValueToCanFrame(newPropValue, candata);
    /* Return the encode error status if encoding failed */
    if (ret != StatusCode::OK)
    {
        /* Log the encoding failure with prop ID and return code */
        ALOGE("Platform_HVAC [TX STEP5] CAN encode FAILED prop=0x%X ret=%d",
              newPropValue.prop, static_cast<int>(ret));
        /* Return the error status from the encode call */
        return ret;
    }
    /* Log the successfully encoded CAN frame ID, DLC, and first four data bytes */
    ALOGI("Platform_HVAC [TX STEP5] encode OK → frame=0x%X dlen=%d "
          "data[0]=0x%02X data[1]=0x%02X data[2]=0x%02X data[3]=0x%02X",
          candata.can_id, candata.len,
          (unsigned)candata.data[0], (unsigned)candata.data[1],
          (unsigned)candata.data[2], (unsigned)candata.data[3]);

    /* ── TX STEP 6: send CAN frame to vehiclehald ──────────────────────────────
       write_CanData sends the frame via IPC to vehiclehald (opc=0xFA).
       vehiclehald forwards it over BHCAN2 to VIP. */
    /* Log the write_CanData call with frame ID and DLC */
    ALOGI("Platform_HVAC [TX STEP6] write_CanData frame=0x%X dlen=%d",
          candata.can_id, candata.len);
    /* Send the encoded CAN-FD frame to vehiclehald via IPC */
    ret = OemVehicleHalCommon::write_CanData(candata);
    /* Return the write error status if the IPC send failed */
    if (ret != StatusCode::OK)
    {
        /* Log the write_CanData failure with prop ID, frame ID, and return code */
        ALOGE("Platform_HVAC [TX STEP6] write_CanData FAILED prop=0x%X frame=0x%X ret=%d",
              newPropValue.prop, candata.can_id, static_cast<int>(ret));
        /* Return the error status from the CAN write call */
        return ret;
    }
    /* Log successful CAN frame transmission */
    ALOGI("Platform_HVAC [TX STEP6] write_CanData OK frame=0x%X", candata.can_id);

    /* ── TX STEP 7: TX cache already updated (no action needed here) ───────────
       The TX cache (mTxCanData_map) was updated atomically inside STEP 5 while
       the parser lock was held.  This eliminates the race window that would exist
       if the cache were updated here after write_CanData: a concurrent set() for
       a sibling signal in the same frame would read a stale seed between STEP 6
       and any external cache-write call. */
    /* Log that the TX cache was already committed atomically during STEP 5 */
    ALOGI("Platform_HVAC [TX STEP7] TX cache already committed in STEP5 (under lock)");

    /* ── TX STEP 8: notify CarService ──────────────────────────────────────────
       doHalEvent fires the VHAL onPropertyEvent callback to CarService.
       CarService uses this to update the HVAC UI (temperature display, fan speed
       indicator, AC/Auto indicator, etc.). */
    /* Log the doHalEvent call that notifies CarService of the new value */
    ALOGI("Platform_HVAC [TX STEP8] doHalEvent → notify CarService prop=0x%X area=%d",
          newPropValue.prop, newPropValue.areaId);
    /* Fire the VHAL onPropertyEvent callback to update CarService */
    doHalEvent(newPropValue);
    /* Log successful completion of the full TX set path */
    ALOGI("Platform_HVAC [TX] set complete prop=0x%X", newPropValue.prop);

    /* Return OK to indicate the full TX path completed successfully */
    return StatusCode::OK;
}

/* ─────────────────────────────────────────────────────────────────────────────
   setPropertyFromVehicle – RX write-back
   Called from SetVehicleSignal() after a signal has been fully decoded.
   Writes the decoded value to PropStore and notifies CarService.
   ───────────────────────────────────────────────────────────────────────────── */

/**
 * @brief Writes a decoded RX signal to PropStore and notifies CarService.
 * @details This function is responsible for:
 *          - Validating the decoded VehiclePropValue via checkParam(); if
 *            invalid, logging an error and returning false.
 *          - Writing the value to mPropStore with EventMode::NEVER (the
 *            explicit doHalEvent() call below fires the CarService callback
 *            instead of PropStore doing it implicitly).
 *          - Logging the stored value via printPropValueLog().
 *          - Calling doHalEvent() to notify CarService of the new value.
 *          Called from SetVehicleSignal() (RX STEP7) after a signal has been
 *          fully decoded from an incoming CAN frame.
 * @param propValue The decoded VehiclePropValue to persist and publish.
 * @return true if the value was validated and written successfully;
 *         false if validation or the PropStore write failed.
 */
bool OemVehicleHalHvacPlatform::setPropertyFromVehicle(const VehiclePropValue& propValue)
{
    /* Log the RX write-back entry with prop ID and area ID */
    ALOGI("Platform_HVAC [RX] setPropertyFromVehicle prop=0x%X area=%d",
          propValue.prop, propValue.areaId);

    /* Validate the decoded value before writing to PropStore */
    if (checkParam(propValue) != StatusCode::OK)
    {
        /* Log the validation failure and return false to signal the error */
        ALOGE("Platform_HVAC [RX] setPropertyFromVehicle: invalid value prop=0x%X",
              propValue.prop);
        /* Return false to indicate that the decoded value was invalid */
        return false;
    }
    /* Write the decoded value to PropStore with EventMode::NEVER */
    const auto result = mPropStore->writeValue(
        getValuePool()->obtain(propValue), false,
        VehiclePropertyStore::EventMode::NEVER);
    /* Return false if the PropStore write failed */
    if (!result.ok())
    {
        /* Log the PropStore write failure for this RX decoded value */
        ALOGE("Platform_HVAC [RX] setPropertyFromVehicle: PropStore write FAILED prop=0x%X",
              propValue.prop);
        /* Return false to indicate the store write did not succeed */
        return false;
    }
    /* Log the stored RX value for tracing */
    printPropValueLog("[RX] setPropertyFromVehicle stored", propValue);
    /* Fire the VHAL onPropertyEvent callback to notify CarService */
    doHalEvent(propValue);
    /* Return true to indicate successful validation, storage, and notification */
    return true;
}

size_t OemVehicleHalHvacPlatform::txFrameCount(int32_t propId) const
{
    return mDataParser->txFramesFor(propId).size();
}

StatusCode OemVehicleHalHvacPlatform::transmitFrameFor(const VehiclePropValue& value,
                                                       bool zero, size_t index)
{
    const vector<uint32_t> frames = mDataParser->txFramesFor(value.prop);
    if (index >= frames.size())
    {
        return StatusCode::INVALID_ARG;
    }
    struct canfd_frame candata;
    (void)memset(&candata, 0x00, sizeof(canfd_frame));
    const StatusCode ret = mDataParser->encodeTxFrameFor(value, frames[index], zero, candata);
    if (ret != StatusCode::OK)
    {
        ALOGE("Platform_HVAC [TX owner] encode FAILED prop=0x%X frame=0x%X ret=%d",
              value.prop, frames[index], static_cast<int>(ret));
        return ret;
    }
    ALOGI("Platform_HVAC [TX owner] prop=0x%X frame=0x%X%s", value.prop, frames[index],
          zero ? " cleared" : "");
    return OemVehicleHalCommon::write_CanData(candata);
}

void OemVehicleHalHvacPlatform::forgetRxFrame(uint32_t frameId)
{
    mDataParser->forgetRxFrame(frameId);
}

uint32_t OemVehicleHalHvacPlatform::txFrameOfSignal(int32_t signalId) const
{
    return mDataParser->txFrameOfSignal(signalId);
}

StatusCode OemVehicleHalHvacPlatform::transmitSignals(
        uint32_t frameId, const vector<pair<int32_t, int32_t>>& fields)
{
    struct canfd_frame candata;
    (void)memset(&candata, 0x00, sizeof(canfd_frame));
    const StatusCode ret = mDataParser->encodeTxSignals(frameId, fields, candata);
    if (ret != StatusCode::OK)
    {
        ALOGE("Platform_HVAC [TX owner] encode FAILED frame=0x%X ret=%d", frameId,
              static_cast<int>(ret));
        return ret;
    }
    ALOGI("Platform_HVAC [TX owner] frame=0x%X %zu signal(s)", frameId, fields.size());
    return OemVehicleHalCommon::write_CanData(candata);
}

/* ─────────────────────────────────────────────────────────────────────────────
   isOwnedProperty / isManagedProperty
   ───────────────────────────────────────────────────────────────────────────── */

/**
 * @brief Reports whether a property ID is owned by this HVAC platform module.
 * @details This function is responsible for:
 *          - Performing an O(1) lookup of propId in mSupportedProps.
 *          - mSupportedProps is built entirely from the XML <properties>
 *            block at startup (initDynamicConfig()) — adding a new property
 *            to the XML is sufficient; no C++ change is required.
 *          Called by the VHAL framework routing layer to decide which
 *          module handles a given property.
 * @param propId The AOSP property ID to check.
 * @return true if propId is owned by this module; false otherwise.
 */
bool OemVehicleHalHvacPlatform::isOwnedProperty(int32_t propId)
{
    /* Perform an O(1) unordered_set lookup and return true if the prop is owned */
    return mSupportedProps.count(propId) > 0;
}

/**
 * @brief Reports whether a property ID is managed by this HVAC platform module.
 * @details This function is responsible for:
 *          - Delegating directly to isOwnedProperty(), since both "owned"
 *            and "managed" map to the same XML-driven supported-props set
 *            for this module.
 * @param propId The AOSP property ID to check.
 * @return true if propId is managed by this module; false otherwise.
 */
bool OemVehicleHalHvacPlatform::isManagedProperty(int32_t propId)
{
    /* Delegate to isOwnedProperty since owned and managed are equivalent here */
    return isOwnedProperty(propId);
}

/* ─────────────────────────────────────────────────────────────────────────────
   checkParam
   ───────────────────────────────────────────────────────────────────────────── */

/**
 * @brief Validates a VehiclePropValue before it is written to PropStore.
 * @details This function is responsible for:
 *          - Stage 1 (config existence): calling mPropStore->getConfig() and
 *            returning INVALID_ARG if it fails, meaning the property was
 *            never registered (programming error or startup race).
 *          - Stage 2 (type correctness): calling checkPropValueType() to
 *            verify the value vector has the correct element count for the
 *            property's declared VehiclePropertyType.
 *          Used in both the TX path (set()) and the RX path
 *          (setPropertyFromVehicle()).
 * @param propValue The VehiclePropValue to validate.
 * @return StatusCode::OK if both stages pass; StatusCode::INVALID_ARG otherwise.
 */
StatusCode OemVehicleHalHvacPlatform::checkParam(const VehiclePropValue& propValue)
{
    /* Extract the property ID for repeated use in this function */
    const int32_t property = propValue.prop;
    /* Look up the registered VehiclePropConfig from PropStore */
    const auto config = mPropStore->getConfig(property);
    /* Return INVALID_ARG if no config exists (unregistered or startup race) */
    if (!config.ok())
    {
        /* Log a warning indicating that no config was found for this prop */
        ALOGW("Platform_HVAC checkParam: no config for prop=0x%X", property);
        /* Return INVALID_ARG to indicate the property is not registered */
        return StatusCode::INVALID_ARG;
    }

    /* Validate the value's element count against the property type */
    StatusCode status = checkPropValueType(propValue);
    /* Log a warning if the type check failed */
    if (status != StatusCode::OK)
    {
        /* Log that the type check failed for this property */
        ALOGW("Platform_HVAC checkParam: type check failed prop=0x%X", property);
    }
    /* Return the status from checkPropValueType */
    return status;
}

/* ─────────────────────────────────────────────────────────────────────────────
   RX path – CAN callback and SetVehicleSignal
   ───────────────────────────────────────────────────────────────────────────── */

/**
 * @brief Static trampoline invoked by vehiclehald for every received CAN frame.
 * @details This function is responsible for:
 *          - Casting the opaque arg pointer back to an OemVehicleHalHvacPlatform
 *            instance.
 *          - Immediately dispatching the frame to that instance's
 *            SetVehicleSignal() method for full RX processing.
 *          Registered once with OemVehicleHalCommon::registerCallback() in
 *          onCreate().
 * @param arg Opaque pointer to the OemVehicleHalHvacPlatform instance
 *        (set at registration time).
 * @param type Frame type identifier supplied by vehiclehald.
 * @param candata The raw received CAN/CAN-FD frame.
 * @return None.
 */
/*static*/
void OemVehicleHalHvacPlatform::callbackFunc(void* const arg, const int type,
                                              const struct canfd_frame candata)
{
    /* Cast the opaque arg pointer back to the OemVehicleHalHvacPlatform instance */
    /* Dispatch the received CAN frame to the instance's SetVehicleSignal method */
    reinterpret_cast<OemVehicleHalHvacPlatform*>(arg)->SetVehicleSignal(type, candata);
}

/**
 * @brief Validates an incoming CAN frame's DLC and compares it to the RX cache.
 * @details This function is responsible for:
 *          - Masking the frame ID and retrieving the cached frame for the
 *            same frame_id/DLC via mDataParser->getCanframeData().
 *          - Returning HVAC_PLT_DATA_NG if no RX cache entry exists yet for
 *            this frame_id (not yet initialised).
 *          - Returning HVAC_PLT_DATA_DLC_ZERO if the cached entry has a
 *            zero DLC (uninitialised).
 *          - Comparing payload bytes only (not the full struct, since
 *            reserved/flags fields may be uninitialised by the driver) and
 *            returning HVAC_PLT_DATA_SAME if the DLC and payload are
 *            unchanged from the cached frame.
 *          - Returning HVAC_PLT_DATA_DLC_VARIABLE_LEN if the cached entry is
 *            marked variable-length and the DLC has changed.
 *          - Returning HVAC_PLT_DATA_OK otherwise, indicating the payload
 *            has changed and decoding should proceed.
 * @param candata The newly received CAN/CAN-FD frame to validate.
 * @return One of HVAC_PLT_DATA_NG, HVAC_PLT_DATA_DLC_ZERO, HVAC_PLT_DATA_SAME,
 *         HVAC_PLT_DATA_DLC_VARIABLE_LEN, or HVAC_PLT_DATA_OK.
 */
int OemVehicleHalHvacPlatform::checkCanData(const canfd_frame& candata)
{
    /* Mask the CAN error bits to obtain the plain frame ID */
    const uint32_t frame_id  = candata.can_id & CAN_ERR_MASK;
    /* Extract the data length code from the received frame */
    const uint8_t  data_dlc  = candata.len;
    /* Allocate a temporary frame to receive the cached entry */
    struct canfd_frame tempdata = {};
    /* Retrieve the cached RX frame for this frame_id and DLC */
    const int get_data = mDataParser->getCanframeData(frame_id, data_dlc, tempdata);

    /* Return NG if no RX cache entry exists for this frame ID */
    if (HVAC_PLT_DATA_NG == get_data)
    {
        /* Log a warning that no RX cache entry was found for this frame */
        ALOGW("Platform_HVAC checkCanData: no RX cache entry frame=0x%X → NG", frame_id);
        /* Return NG to indicate the RX cache is not yet initialised for this frame */
        return HVAC_PLT_DATA_NG;
    }
    /* Return DLC_ZERO if the cached entry has a zero DLC (uninitialised) */
    if (HVAC_PLT_DATA_DLC_ZERO == get_data)
    {
        /* Log a warning that the cached entry has zero DLC */
        ALOGW("Platform_HVAC checkCanData: cached DLC=0 frame=0x%X → DLC_ZERO", frame_id);
        /* Return DLC_ZERO to indicate the cached frame is uninitialised */
        return HVAC_PLT_DATA_DLC_ZERO;
    }
    /* The first reception of a frame is decoded whatever it carries: the
       cache entry it is compared with is the zero-filled one the XML seeded,
       and a frame whose signals are all 0 would otherwise read as unchanged
       and never be published. */
    if (!mDataParser->isRxReceived(frame_id))
    {
        ALOGI("Platform_HVAC checkCanData: frame=0x%X first reception → OK", frame_id);
        return HVAC_PLT_DATA_OK;
    }
    /* Compare payload bytes only (not the full struct).
       canfd_frame has reserved/flags fields that drivers may leave uninitialised;
       comparing them would cause identical payloads to never report SAME. */
    /* Check whether the DLC and all payload bytes are identical to the cached frame */
    if (tempdata.len == candata.len &&
        0 == memcmp(candata.data, tempdata.data, candata.len))
    {
        /* Log that the payload is unchanged from the last received frame */
        ALOGV("Platform_HVAC checkCanData: frame=0x%X payload unchanged → SAME", frame_id);
        /* Return SAME to indicate no signals changed in this frame */
        return HVAC_PLT_DATA_SAME;
    }
    /* Return DLC_VARIABLE_LEN if the cached entry is marked variable-length and DLC changed */
    if (HVAC_PLT_DATA_DLC_VARIABLE_LEN == get_data)
    {
        /* Log the DLC change for this variable-length frame */
        ALOGI("Platform_HVAC checkCanData: frame=0x%X DLC changed %d→%d → VARIABLE_LEN",
              frame_id, tempdata.len, data_dlc);
        /* Return DLC_VARIABLE_LEN so the caller can skip out-of-range signals */
        return HVAC_PLT_DATA_DLC_VARIABLE_LEN;
    }
    /* Log that the payload changed and signal decoding should proceed */
    ALOGI("Platform_HVAC checkCanData: frame=0x%X payload changed → OK", frame_id);
    /* Return OK to indicate a changed payload that should be decoded */
    return HVAC_PLT_DATA_OK;
}

/**
 * @brief Processes one received CAN frame end-to-end — the full RX path.
 * @details This function is responsible for:
 *          - STEP1: filtering out frames whose IDs are not present in the
 *            XML RX map (mDataParser->getRxFrameIds()), returning silently
 *            (no log) to avoid log spam on unrelated bus traffic.
 *          - STEP2: validating the frame via checkCanData() and returning
 *            early on NG or SAME results (nothing changed / cache not ready).
 *          - STEP3: calling isCandatamodified() to determine exactly which
 *            signals changed their bits versus the cached frame, producing
 *            diff_prop_ids.
 *          - STEP4 (per changed signal): looking up the signal descriptor via
 *            get_signal_data_config(), and — for variable-length frames —
 *            skipping any signal whose byte range extends beyond the
 *            received DLC via CheckAnalizeEnd().
 *          - STEP5 (per changed signal): decoding the CAN frame bits into a
 *            typed VehiclePropData via ConvertCanFrameToVehiclePropValue(),
 *            which also resolves proxy signal IDs back to AOSP property IDs.
 *          - STEP6 (per changed signal): allocating and filling a
 *            VehiclePropValue (prop, area, timestamp, status, typed value)
 *            via createVehiclePropValue() and setVehiclePropValue().
 *          - STEP7 (per changed signal): calling setPropertyFromVehicle() to
 *            persist the value to PropStore and notify CarService.
 *          - STEP8: updating the RX cache via setCanframeData() only after
 *            all changed signals in the frame have been fully processed, so
 *            the next frame's change detection is relative to this one.
 *          - Emitting an ALOGI/ALOGE/ALOGW trace line at every step and
 *            branch so the full RX flow can be reconstructed from logcat.
 * @param type Frame type identifier supplied by vehiclehald (via callbackFunc).
 * @param candata The received CAN/CAN-FD frame to process.
 * @return None.
 */
void OemVehicleHalHvacPlatform::SetVehicleSignal(int type,
                                                   const struct canfd_frame& candata)
{
    /* Mask the CAN error bits to obtain the plain frame ID for all subsequent lookups */
    const uint32_t frame_id = candata.can_id & CAN_ERR_MASK;

    /* ── RX STEP 1: frame_id filter ────────────────────────────────────────────
       Accept only frames whose IDs appear in the XML RX map (dir='in').
       mDataParser->getRxFrameIds() returns an unordered_set built once at
       xmlOpenRead() time — O(1) lookup, no hardcoded frame ID constants. */
    /* Check whether this frame ID is present in the XML RX map */
    if (mDataParser->getRxFrameIds().count(frame_id) == 0)
    {
        /* Not our frame — return without logging to avoid log spam */
        return;
    }
    /* Log that the frame was accepted by the RX filter */
    ALOGV("Platform_HVAC [RX STEP1] frame=0x%X type=%d dlc=%d accepted",
          frame_id, type, candata.len);
    if (mFrameObserver)
    {
        mFrameObserver(frame_id);
    }

    /* ── RX STEP 2: validate DLC and compare payload against RX cache ──────────
       checkCanData returns:
         NG            → cache not initialised yet (should not happen after first frame)
         SAME          → payload identical to last received frame → nothing changed, skip
         DLC_ZERO      → cache entry has zero DLC (uninitialised)
         DLC_VARIABLE_LEN → DLC changed since last frame (variable-length frame)
         OK            → payload changed, proceed with signal decoding */
    /* Validate the frame DLC and compare its payload against the RX cache */
    const int check_data = checkCanData(candata);
    /* Log the checkCanData result for this frame */
    ALOGV("Platform_HVAC [RX STEP2] checkCanData result=%d frame=0x%X", check_data, frame_id);
    /* Return early if the cache is not ready for this frame */
    if (HVAC_PLT_DATA_NG   == check_data) { return; }
    /* Return early if the payload is identical to the last received frame */
    if (HVAC_PLT_DATA_SAME == check_data) { return; }

    /* ── RX STEP 3: detect which signals changed (per-signal bit comparison) ───
       isCandatamodified compares each signal's exact bit range in the new frame
       against the RX cache.  Only signals with at least one changed bit are added
       to diff_prop_ids.  This prevents redundant PropStore writes and doHalEvent
       calls for signals that happen to share a frame but did not change. */
    /* Declare the vector that will receive the IDs of changed signals */
    std::vector<uint32_t> diff_prop_ids;
    /* Perform per-signal bit comparison against the RX cache to find changed signals */
    (void)mDataParser->isCandatamodified(candata, diff_prop_ids);
    /* Log the number of signals that changed in this frame */
    ALOGI("Platform_HVAC [RX STEP3] isCandatamodified frame=0x%X → %zu signal(s) changed",
          frame_id, diff_prop_ids.size());

    /* Log if no signals changed (e.g. all bits were stable despite DLC change) */
    if (diff_prop_ids.empty())
    {
        /* Log that no signal bits changed — no further processing needed */
        ALOGI("Platform_HVAC [RX STEP3] no signals changed in frame=0x%X — skipping", frame_id);
    }

    /* ── RX STEPS 4–7: per-changed-signal decode loop ─────────────────────────*/
    /* The events of this frame's signals are delivered together when the
       function returns, one per property and area. */
    const FrameEventScope frameEvents(*this);
    /* Iterate over each signal ID that was identified as changed */
    for (const uint32_t prop_id : diff_prop_ids)
    {
        /* Log the start of processing for this changed signal */
        ALOGI("Platform_HVAC [RX] processing changed signal prop_id=0x%X in frame=0x%X",
              prop_id, frame_id);

        /* ── RX STEP 4: look up signal descriptor from XML RX map ─────────────
           get_signal_data_config retrieves the OemVehicleHvacPlatformSignalData
           struct: { signal_id, data_start, data_end, start_bit_pos, end_bit_pos }
           which defines exactly where in the CAN frame this signal lives. */
        /* Allocate a signal descriptor struct to receive the XML RX map entry */
        OemVehicleHvacPlatformSignalData signalData = {};
        /* Look up the signal descriptor for this prop_id within the given frame */
        StatusCode ret = mDataParser->get_signal_data_config(frame_id, prop_id,
                                                              &signalData);
        /* Skip this signal if no descriptor was found in the XML RX map */
        if (ret != StatusCode::OK)
        {
            /* Log the failure to find a signal descriptor for this prop/frame pair */
            ALOGE("Platform_HVAC [RX STEP4] get_signal_data_config FAILED "
                  "frame=0x%X prop=0x%X", frame_id, prop_id);
            /* Continue to the next changed signal */
            continue;
        }
        /* Log the retrieved signal descriptor with byte range and bit positions */
        ALOGI("Platform_HVAC [RX STEP4] signal descriptor OK prop=0x%X "
              "bytes[%d..%d] sbit=%d ebit=%d",
              prop_id, signalData.data_start, signalData.data_end,
              signalData.start_bit_pos, signalData.end_bit_pos);

        /* Variable-length frame: skip this signal if its byte range extends
           beyond the actual received DLC (signal is absent in this frame). */
        /* Check if the frame is variable-length and the signal is out of range */
        if (HVAC_PLT_DATA_DLC_VARIABLE_LEN == check_data)
        {
            /* Skip the signal if its byte range exceeds the received DLC */
            if (mDataParser->CheckAnalizeEnd(signalData, candata.len))
            {
                /* Log that this signal is beyond the received DLC and will be skipped */
                ALOGI("Platform_HVAC [RX STEP4] signal prop=0x%X beyond DLC=%d — skip",
                      prop_id, candata.len);
                /* Continue to the next changed signal */
                continue;
            }
        }

        /* ── RX STEP 5: decode CAN frame bits → typed VehiclePropData ─────────
           ConvertCanFrameToVehiclePropValue:
             a) GetdataFromCanData: builds MSB-first binary string of all frame bytes,
                then extracts the signal's bit range as a binary substring
             b) getHvacData: resolves proxy signals back to AOSP property IDs
                (e.g. signal 0x15600504 → HVAC_TEMPERATURE_SET, area=RIGHT),
                converts the binary string to a uint64_t, and scales it
                (temperature raw / 2.0 → float Celsius) */
        /* Declare the typed VehiclePropData struct to receive the decoded value */
        OemVehicleHvacPlatformDataParser::VehiclePropData propData;
        /* Declare the area ID array (supports dual-area proxy signals) */
        int32_t area_id[2] = {0, 0};
        /* Log the start of decoding for this signal from the received frame */
        ALOGI("Platform_HVAC [RX STEP5] decoding signal prop=0x%X from frame=0x%X",
              prop_id, frame_id);
        /* Decode the CAN frame bits into a typed VehiclePropData value */
        ret = mDataParser->ConvertCanFrameToVehiclePropValue(signalData, candata,
                                                              propData, area_id);
        /* Handle decode failure or intentional discard */
        if (ret != StatusCode::OK)
        {
            /* NOT_AVAILABLE means the signal was discarded by design — a raw
               with no entry in an XML map= table (see has_value_map handling
               in getHvacData()). It is logged at warning level so it stays
               distinguishable from a genuine decode failure. */
            /* Check whether the signal was discarded by design (no XML map entry) */
            if (ret == StatusCode::NOT_AVAILABLE)
            {
                /* Log at ALOGW level because this is expected by-design behavior */
                ALOGW("Platform_HVAC [RX STEP5] signal prop=0x%X frame=0x%X "
                      "DISCARDED (raw value not in XML map=) — by design, "
                      "skipping STEP6/STEP7 for this signal",
                      prop_id, frame_id);
            }
            else
            {
                /* Log at ALOGE level because this is an unexpected decode failure */
                ALOGE("Platform_HVAC [RX STEP5] ConvertCanFrameToVehiclePropValue FAILED "
                      "frame=0x%X prop=0x%X ret=%d", frame_id, prop_id,
                      static_cast<int>(ret));
            }
            /* Continue to the next changed signal */
            continue;
        }
        /* Log the successfully decoded prop ID and resolved area ID */
        ALOGI("Platform_HVAC [RX STEP5] decode OK → resolved_prop=0x%X area=%d",
              propData.getProp(), area_id[0]);

        /* ── RX STEP 6: fill VehiclePropValue struct ───────────────────────────
           Allocate a new VehiclePropValue from the pool and populate it with
           the decoded property ID, area ID, timestamp, and typed value. */
        /* Determine the property type for the resolved AOSP property ID */
        const VehiclePropertyType dataType = getPropType(propData.getProp());
        /* Allocate a new VehiclePropValue from the value pool for this type */
        const auto vSignalData = createVehiclePropValue(dataType);
        /* Set the resolved AOSP property ID on the new VehiclePropValue */
        vSignalData->prop      = propData.getProp();
        /* Set a fresh monotonic timestamp for this decoded value */
        vSignalData->timestamp = elapsedRealtimeNano();
        /* Set the resolved area ID (from proxy signal mapping or direct signal ID) */
        vSignalData->areaId    = area_id[0];
        /* Mark the property status as AVAILABLE */
        vSignalData->status    = VehiclePropertyStatus::AVAILABLE;

        /* Log the VehiclePropValue being filled with prop ID, area ID, and timestamp */
        ALOGI("Platform_HVAC [RX STEP6] filling VehiclePropValue prop=0x%X area=%d ts=%lld",
              vSignalData->prop, vSignalData->areaId,
              static_cast<long long>(vSignalData->timestamp));
        /* Populate the typed value fields from the decoded VehiclePropData */
        ret = mDataParser->setVehiclePropValue(dataType, propData, vSignalData.get());
        /* Skip this signal if populating the value fields failed */
        if (ret != StatusCode::OK)
        {
            /* Log the failure to populate the VehiclePropValue typed fields */
            ALOGE("Platform_HVAC [RX STEP6] setVehiclePropValue FAILED frame=0x%X prop=0x%X",
                  frame_id, propData.getProp());
            /* Continue to the next changed signal */
            continue;
        }
        /* ── RX STEP 6b: merge one element of a vector property ───────────────
           A signal declaring index= carries ONE element of an INT32_VEC whose
           other elements arrive on other signals, and often on other frames.
           Publishing the decoded value on its own would replace the whole
           vector with a one-element one and wipe the elements already
           received, so the stored value is read back and only this element is
           replaced. Signals without index= (every existing one) are
           untouched. */
        if (signalData.vec_index >= 0)
        {
            /* The decoded element, as setVehiclePropValue left it */
            if (vSignalData->value.int32Values.empty())
            {
                ALOGE("Platform_HVAC [RX STEP6b] prop=0x%X index=%d decoded no "
                      "value — skip", vSignalData->prop, signalData.vec_index);
                continue;
            }
            const int32_t element = vSignalData->value.int32Values[0];
            const size_t  want    =
                    static_cast<size_t>(signalData.vec_index) + 1U;

            /* Read the vector as it stands. Seeded at registration from
               <area values='...'/>, so in a well-formed config it already has
               its full length; widen with zeros if it does not. */
            VehiclePropValue probe{};
            probe.prop   = vSignalData->prop;
            probe.areaId = vSignalData->areaId;
            const auto current = mPropStore->readValue(probe);
            std::vector<int32_t> merged;
            if (current.ok() && current.value() != nullptr)
            {
                merged = current.value()->value.int32Values;
            }
            if (merged.size() < want)
            {
                ALOGW("Platform_HVAC [RX STEP6b] prop=0x%X holds %zu element(s) "
                      "but index=%d needs %zu — widening with zeros; seed it "
                      "with <area values='...'/>",
                      vSignalData->prop, merged.size(), signalData.vec_index,
                      want);
                merged.resize(want, 0);
            }
            merged[static_cast<size_t>(signalData.vec_index)] = element;
            vSignalData->value.int32Values = merged;
            ALOGI("Platform_HVAC [RX STEP6b] prop=0x%X element[%d]=%d of %zu",
                  vSignalData->prop, signalData.vec_index, element,
                  merged.size());
        }

        /* Log the fully populated VehiclePropValue for tracing */
        printPropValueLog("[RX STEP6] VehiclePropValue", *vSignalData);

        /* ── RX STEP 7: write to PropStore and notify CarService ───────────────
           setPropertyFromVehicle writes the value to PropStore (EventMode::NEVER)
           then calls doHalEvent() to fire the onPropertyEvent callback to
           CarService, which updates the HVAC UI (temperature display etc.). */
        /* Log the setPropertyFromVehicle call for this decoded signal */
        ALOGI("Platform_HVAC [RX STEP7] setPropertyFromVehicle prop=0x%X area=%d",
              vSignalData->prop, vSignalData->areaId);
        /* Write the decoded value to PropStore and notify CarService.
           A property this module did not register belongs to another
           component. HondaHvacModule registers Honda's vendor HVAC
           properties, and its handleInbound() is the only place that
           calls setStatus(AVAILABLE) — write straight to the store and
           the value lands but the property stays NOT_INITIALIZED, so
           every get() answers NOT_AVAILABLE. Hand it to the owner
           instead. Falls back to the local write when no router has
           been set, so behaviour without the dispatch is unchanged. */
        const bool routed = (mSupportedProps.count(vSignalData->prop) == 0)
                            && static_cast<bool>(mRouteToOwner);
        const bool ok = routed ? mRouteToOwner(*vSignalData)
                               : setPropertyFromVehicle(*vSignalData);
        if (routed)
        {
            ALOGI("Platform_HVAC [RX STEP7] routed prop=0x%X to its owner",
                  vSignalData->prop);
        }
        /* Log the outcome of the setPropertyFromVehicle call */
        if (!ok)
        {
            /* Log that setPropertyFromVehicle failed for this decoded signal */
            ALOGE("Platform_HVAC [RX STEP7] setPropertyFromVehicle FAILED prop=0x%X",
                  propData.getProp());
        }
        else
        {
            /* Log that CarService was successfully notified of the new value */
            ALOGI("Platform_HVAC [RX STEP7] CarService notified prop=0x%X area=%d",
                  vSignalData->prop, vSignalData->areaId);
        }
    }

    /* ── RX STEP 8: update RX cache ────────────────────────────────────────────
       Store the new frame as the reference for the next isCandatamodified call.
       This must happen AFTER all signals have been processed so that the change
       detection in the next frame is relative to this fully-processed frame. */
    /* Log the RX cache update with the current frame ID */
    ALOGI("Platform_HVAC [RX STEP8] updating RX cache frame=0x%X", frame_id);
    /* Update the RX cache so the next frame comparison is relative to this frame */
    const StatusCode cacheRet = mDataParser->setCanframeData(frame_id, candata);
    /* Log the outcome of the RX cache update */
    if (cacheRet != StatusCode::OK)
    {
        /* Log an error if the RX cache update failed */
        ALOGE("Platform_HVAC [RX STEP8] setCanframeData FAILED frame=0x%X", frame_id);
    }
    else
    {
        /* Log successful RX cache update */
        ALOGI("Platform_HVAC [RX STEP8] RX cache updated frame=0x%X", frame_id);
    }
    /* Log completion of the full RX SetVehicleSignal path for this frame */
    ALOGI("Platform_HVAC [RX] SetVehicleSignal complete frame=0x%X", frame_id);
}

}  /* namespace hvac_platform */
}  /* namespace impl */
}  /* namespace V1_0 */
}  /* namespace vehicle_m */
}  /* namespace automotive */
}  /* namespace hardware */
}  /* namespace panasonic */
}  /* namespace vendor */
