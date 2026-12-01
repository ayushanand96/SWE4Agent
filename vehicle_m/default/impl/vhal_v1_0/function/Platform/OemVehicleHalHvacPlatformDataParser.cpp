/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2025
 *
 * OemVehicleHalHvacPlatformDataParser.cpp
 *
 * Implements both TX (ConvertVehiclePropValueToCanFrame) and
 * RX (ConvertCanFrameToVehiclePropValue) for the hvac_Platform module.
 *
 * Config-driven revision summary:
 *
 *   TX isCanFrameID() — iterates TX map checking sigData.aosp_prop_id.
 *     All XML aosp_prop placeholders are filled — pure XML-driven path only.
 *
 *   TX ConvertVehiclePropValueToCanFrame() Step A — XML-driven proxy resolution:
 *     searches TX map for signal where aosp_prop_id==prop AND area_id==areaId.
 *     Returns INVALID_ARG immediately if no match (no hardcoded fallback).
 *
 *   TX propValueToRaw() — float scale driven from sigDef.scale (not hardcoded x2).
 *
 *   RX getHvacData() — accepts OemVehicleHvacPlatformSignalData (not raw prop_id).
 *     Uses signalData.aosp_prop_id and signalData.area_id directly.
 *     No hardcoded HVAC_PLT_PSN_TEMP_PROXY_ID / HVAC_PLT_DRV_TEMP_PROXY_ID checks.
 *
 *   RX setPropValue() — scale and offset driven from signalData.
 *
 *   getRxFrameIds() — built from mRxFrameData_map at XML load time.
 *     Used by SetVehicleSignal() RX STEP 1 (replaces hardcoded 0x5CA/0x5CB).
 *
 * TX encode flow (grep: Platform_HVAC [TX ENCODE]):
 *   set() -> isCanFrameID() -> ConvertVehiclePropValueToCanFrame()
 *     Step A: XML-driven aosp_prop_id + area_id -> ALL matching signal_ids
 *             (not just the first — enables one property write to drive
 *             multiple companion signals in the same frame, e.g. a temperature
 *             JUMP value signal + its fixed HVACFunc_Req command signal)
 *     Step B: look up TX frame definition in mTxFrameData_map[matchedSignalIds[0]]
 *     Step D: seed outFrame from TX cache (once, shared by all matched signals)
 *     For each matched signal_id:
 *       Step C: find signal descriptor inside the frame
 *       Step E: propValueToRaw(propValue, sigDef.scale, sigDef.offset)
 *               (scale<=0 -> raw=offset, the "fixed value signal" pattern)
 *       Step F: encodeValueToFrame() into the shared outFrame
 *     Step G: update TX cache atomically (once, after all signals encoded)
 *
 * RX decode flow (grep: Platform_HVAC [RX ...]):
 *   SetVehicleSignal() -> isCandatamodified() -> get_signal_data_config()
 *                     -> ConvertCanFrameToVehiclePropValue()
 *                     -> GetdataFromCanData() -> getHvacData(signalData) -> setPropValue(scale, offset)
 */
#define LOG_TAG "OemVehicleHvacPlatformDataParser"
#include <log/log.h>
#include <cstring>
#include <bitset>
#include <sstream>
#include <algorithm>
#include "OemVehicleHalHvacPlatformDataParser.h"

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace hvac_platform {

using namespace android::hardware::automotive::vehicle;

/* ─────────────────────────────────────────────────────────────────────────────
   Constructor / Destructor
   ───────────────────────────────────────────────────────────────────────────── */

/**
 * @brief Constructs the data parser and loads the XML signal configuration.
 * @details This function is responsible for:
 *          - Calling xmlOpenRead() with HVAC_PLT_SIGNAL_XML to populate all
 *            RX/TX maps and the property config list.
 *          - Logging an error if XML loading fails.
 * @return None (constructor).
 */
OemVehicleHvacPlatformDataParser::OemVehicleHvacPlatformDataParser()
{
    /* Log construction and indicate XML signal config is being loaded */
    ALOGI("Platform_HVAC [DataParser] constructor — loading XML signal config");
    /* Load the XML signal configuration; log an error if it fails */
    if (!xmlOpenRead(HVAC_PLT_SIGNAL_XML))
    {
        ALOGE("Platform_HVAC [DataParser] FAILED to load XML signal config");
    }
}

/**
 * @brief Destroys the data parser instance.
 * @details This function is responsible for:
 *          - Default destruction; owned maps clean themselves up.
 * @return None (destructor).
 */
OemVehicleHvacPlatformDataParser::~OemVehicleHvacPlatformDataParser() = default;

/**
 * @brief Loads either the RX or TX section of the XML signal configuration.
 * @details This function is responsible for:
 *          - Constructing an OemVehicleHvacPlatformXMLParser and calling
 *            Read(type) to parse signalconf_hvac_platform.xml.
 *          - Copying the resulting RX/TX frame maps, RX/TX CAN data caches,
 *            and property config list into this parser's member maps.
 *          - Rebuilding mRxFrameIds from mRxFrameData_map for O(1) RX frame
 *            filtering.
 * @param type Direction selector for which XML section to load.
 * @return true if parsing succeeded; false if the XML parser's Read() failed.
 */
bool OemVehicleHvacPlatformDataParser::xmlOpenRead(int type)
{
    /* Log the XML open-read attempt with the type parameter */
    ALOGI("Platform_HVAC [DataParser] xmlOpenRead type=%d", type);
    /* Instantiate the XML parser for this read operation */
    OemVehicleHvacPlatformXMLParser parser;
    /* Invoke the parser; return false immediately if parsing fails */
    if (!parser.Read(type))
    {
        ALOGE("Platform_HVAC [DataParser] xmlOpenRead: XML parser Read() failed");
        return false;
    }
    /* Copy the RX frame configuration map from the parser result */
    mRxFrameData_map = parser.getRxFrameConfig();
    /* Copy the RX CAN data cache map from the parser result */
    mRxCanData_map   = parser.getRxCanDataMap();
    /* Copy the TX frame configuration map from the parser result */
    mTxFrameData_map = parser.getTxFrameConfig();
    /* Copy the TX CAN data cache map from the parser result */
    mTxCanData_map   = parser.getTxCanDataMap();
    /* Copy the property configuration list from the parser result */
    mPropertyConfigs = parser.getPropertyConfigs();

    /* Build RX frame ID set for O(1) frame filtering in SetVehicleSignal() STEP 1 */
    mRxFrameIds.clear();
    /* Iterate each RX frame map entry and insert its frame ID into the set */
    for (const auto& entry : mRxFrameData_map)
    {
        mRxFrameIds.insert(entry.first);
    }

    /* Log successful completion with counts of loaded data structures */
    ALOGI("Platform_HVAC [DataParser] xmlOpenRead OK — "
          "RX frames=%zu  TX prop entries=%zu  RX frame IDs=%zu  property configs=%zu",
          mRxFrameData_map.size(), mTxFrameData_map.size(),
          mRxFrameIds.size(), mPropertyConfigs.size());
    return true;
}

/* ── Property config accessor ────────────────────────────────────────────────── */

/**
 * @brief Returns the property configuration list parsed from the XML.
 * @details This function is responsible for:
 *          - Returning mPropertyConfigs as populated by xmlOpenRead().
 * @return A const reference to the vector of XmlPropertyConfig entries.
 */
const vector<XmlPropertyConfig>& OemVehicleHvacPlatformDataParser::getPropertyConfigs() const
{
    /* Return the property configuration list populated during XML loading */
    return mPropertyConfigs;
}

/* ── RX frame ID set accessor ────────────────────────────────────────────────── */

/**
 * @brief Returns the set of all known RX CAN frame IDs.
 * @details This function is responsible for:
 *          - Returning mRxFrameIds, built once from mRxFrameData_map at
 *            xmlOpenRead() time.
 * @return A const reference to the unordered_set of RX frame IDs.
 */
const unordered_set<uint32_t>& OemVehicleHvacPlatformDataParser::getRxFrameIds() const
{
    /* Return the set of RX frame IDs built at XML load time */
    return mRxFrameIds;
}

/* ═════════════════════════════════════════════════════════════════════════════
   TX PATH
   ═════════════════════════════════════════════════════════════════════════════ */

/**
 * @brief Checks whether an AOSP property has a corresponding TX CAN signal (config-driven).
 * @details This function is responsible for:
 *          - Searching every TX signal in mTxFrameData_map for one whose
 *            aosp_prop_id matches propId (replaces the previous hardcoded
 *            if-chain for TEMPERATURE/DEFROSTER/SEAT).
 *          - All aosp_prop attributes in the XML are now fully resolved —
 *            direct-map signals and proxy signals alike carry the correct
 *            AOSP property IDs, so no hardcoded fallback exists or is needed.
 *          Grep tag: Platform_HVAC [TX isCanFrameID]
 * @param propId The AOSP property ID to check.
 * @return true if a TX CAN frame mapping exists; false otherwise.
 */
bool OemVehicleHvacPlatformDataParser::isCanFrameID(int32_t propId) const
{
    /* ── XML-driven search ───────────────────────────────────────────────────── */
    /* Iterate every TX frame entry to find a signal matching the requested property */
    for (const auto& entry : mTxFrameData_map)
    {
        /* Iterate all signals within this TX frame entry */
        for (const auto& sigPair : entry.second.getSignalData())
        {
            /* Check whether this signal's aosp_prop_id matches the queried property */
            if (sigPair.second.aosp_prop_id == propId)
            {
                /* Log the successful match with full diagnostic context */
                ALOGI("Platform_HVAC [TX isCanFrameID] prop=0x%X FOUND via XML "
                      "(signal=0x%X aosp_prop_id=0x%X frame=0x%X)",
                      propId,
                      (unsigned)sigPair.second.signal_id,
                      (unsigned)sigPair.second.aosp_prop_id,
                      entry.second.getFrameId());
                return true;
            }
        }
    }

    /* ── Fallback: direct map lookup (covers direct-ID signals) ──────────────────
     * (This is now redundant because aosp_prop_id == signal_id for direct signals,
     *  so the loop above already covers them.  Retained for clarity.) */

    /* Log that the property was not found in the TX map */
    ALOGI("Platform_HVAC [TX isCanFrameID] prop=0x%X NOT FOUND in TX map", propId);
    return false;
}

/**
 * @brief Looks up the TX CAN frame ID for a given signal/property ID.
 * @details This function is responsible for:
 *          - Finding propId directly in mTxFrameData_map and returning its
 *            frame_id, or 0 with a warning log if not found.
 * @param propId The AOSP property (or signal) ID to look up.
 * @return The TX CAN frame_id, or 0 if not found.
 */
uint32_t OemVehicleHvacPlatformDataParser::getCanFrameID(int32_t propId) const
{
    /* Look up the property ID in the TX frame data map */
    const auto it = mTxFrameData_map.find(static_cast<uint32_t>(propId));
    /* Return 0 with a warning if the property is not present in the TX map */
    if (it == mTxFrameData_map.end())
    {
        ALOGW("Platform_HVAC [TX getCanFrameID] prop=0x%X NOT in TX map", propId);
        return 0U;
    }
    /* Extract the CAN frame ID from the located TX frame definition */
    const uint32_t frameId = it->second.getFrameId();
    /* Log the resolved mapping from property ID to CAN frame ID */
    ALOGI("Platform_HVAC [TX getCanFrameID] prop=0x%X -> CAN frame=0x%X",
          propId, frameId);
    return frameId;
}

/**
 * @brief Encodes a VehiclePropValue into a canfd_frame (config-driven revision).
 * @details This function is responsible for:
 *          - Step A (XML-driven proxy resolution): iterating
 *            mTxFrameData_map to find ALL signals whose aosp_prop_id ==
 *            propValue.prop and area_id == propValue.areaId (or ALL/0),
 *            producing matchedSignalIds; returns INVALID_ARG if no match is
 *            found. Collecting every match (not just the first) is what
 *            allows one property write to drive several companion CAN
 *            signals packed into the same physical frame — e.g. writing a
 *            temperature JUMP target updates both the real value signal
 *            (HVACJumpVAL) and its fixed command/enum companion signal
 *            (HVACFunc_Req) in a single set() call. XML aosp_prop is fully
 *            resolved for all signals including DEFROSTER and
 *            SEAT_TEMP/SEAT_VENT.
 *          - Step B: locating the TX frame definition (shared by all
 *            matched signals) via equal_range() on the first matched ID.
 *          - Step D: seeding outFrame from the TX cache (read-modify-write)
 *            if present, or zero-filling it otherwise — done once, before
 *            the per-signal loop, so every matched signal is merged into
 *            the same outFrame.
 *          - For each matched signal ID:
 *              Step C: locating the signal descriptor inside the frame's
 *              signal map.
 *              Step E: converting propValue to a raw value via
 *              propValueToRaw(propValue, sigDef.scale, sigDef.offset) —
 *              scale<=0 yields raw=offset (the "fixed value signal"
 *              pattern used by HVACFunc_Req-style companion signals).
 *              Step F: encoding the raw value's bits into outFrame via
 *              encodeValueToFrame().
 *          - Step G: atomically updating the TX cache (mTxCanData_map)
 *            once, after all matched signals have been encoded, while
 *            mLock is held, before returning.
 *          Grep tag: Platform_HVAC [TX ENCODE Step*]
 * @param propValue The VehiclePropValue to encode.
 * @param outFrame Output canfd_frame populated with the encoded bits.
 * @return StatusCode::OK on success; StatusCode::INVALID_ARG on any lookup failure.
 */
StatusCode OemVehicleHvacPlatformDataParser::ConvertVehiclePropValueToCanFrame(
        const VehiclePropValue& propValue,
        canfd_frame&            outFrame)
{
    /* Acquire the mutex lock to protect shared TX map and cache access */
    MuxGuard lock(mLock);

    /* Log the TX encode entry point with property and area identifiers */
    ALOGI("Platform_HVAC [TX ENCODE StepA] enter ConvertVehiclePropValueToCanFrame "
          "prop=0x%X area=%d", propValue.prop, propValue.areaId);

    /* ── Step A: XML-driven proxy resolution ─────────────────────────────────────
     * For each TX signal, check if aosp_prop_id matches the AOSP property being set
     * AND area_id matches the requested zone. ALL matching signal_ids are collected
     * (not just the first) so that a single property write can drive multiple
     * companion CAN signals packed into the same physical frame — e.g. a temperature
     * JUMP target write must update both the real value signal (HVACJumpVAL) and a
     * fixed command/enum companion signal (HVACFunc_Req) in one shot. */
    /* Collect every matching signal ID for this property/area combination */
    vector<uint32_t> matchedSignalIds;

    /* Iterate every TX frame entry searching for matching AOSP property and area */
    for (const auto& entry : mTxFrameData_map)
    {
        /* Iterate all signals within this TX frame entry */
        for (const auto& sigPair : entry.second.getSignalData())
        {
            /* Reference the signal descriptor for readability */
            const OemVehicleHvacPlatformSignalData& sig = sigPair.second;
            /* Check whether this signal's aosp_prop_id matches the requested property */
            if (sig.aosp_prop_id == propValue.prop)
            {
                /* For multi-area properties check area; for ALL-area props any area matches */
                if (sig.area_id == HVAC_PLT_AREA_ALL ||
                    sig.area_id == propValue.areaId   ||
                    propValue.areaId == 0)
                {
                    /* Record the matching signal ID, skipping duplicates already collected */
                    const uint32_t sigId = static_cast<uint32_t>(sig.signal_id);
                    if (std::find(matchedSignalIds.begin(), matchedSignalIds.end(), sigId) ==
                        matchedSignalIds.end())
                    {
                        matchedSignalIds.push_back(sigId);
                        /* Log the successful XML match with full diagnostic context */
                        ALOGI("Platform_HVAC [TX ENCODE StepA] XML match: "
                              "prop=0x%X area=%d -> signal=0x%X (aosp_prop_id=0x%X area_id=%d)",
                              propValue.prop, propValue.areaId,
                              sigId,
                              (unsigned)sig.aosp_prop_id, sig.area_id);
                    }
                }
                else
                {
                    /* Log that the property matched but the area did not */
                    ALOGI("Platform_HVAC [TX ENCODE StepA] prop=0x%X aosp_prop_id MATCHED "
                          "but area MISMATCH (requested area=%d, signal area_id=%d, "
                          "signal=0x%X) — skipping this signal",
                          propValue.prop, propValue.areaId, sig.area_id,
                          (unsigned)sig.signal_id);
                }
            }
        }
    }

    /* Return INVALID_ARG if no TX signal could be found for this property and area */
    if (matchedSignalIds.empty())
    {
        ALOGE("Platform_HVAC [TX ENCODE StepA] FAIL — no TX signal found for "
              "prop=0x%X area=%d. "
              "Check XML aosp_prop/area attributes (TODO placeholders not yet filled).",
              propValue.prop, propValue.areaId);
        return StatusCode::INVALID_ARG;
    }
    ALOGI("Platform_HVAC [TX ENCODE StepA] %zu companion signal(s) matched for "
          "prop=0x%X area=%d", matchedSignalIds.size(), propValue.prop, propValue.areaId);

    /* ── Step B: Find TX frame definition in mTxFrameData_map ───────────────────── *
     * All matched signals belong to the same physical frame (that is how they were
     * found in Step A), so the frame_id/dlen only need to be resolved once, using
     * the first matched signal ID. */
    /* Look up the range of TX frame entries keyed by the first matched signal ID */
    auto range = mTxFrameData_map.equal_range(matchedSignalIds.front());
    /* Return INVALID_ARG if no TX mapping exists for this signal ID */
    if (range.first == range.second)
    {
        ALOGE("Platform_HVAC [TX ENCODE StepB] FAIL — no TX mapping for signal=0x%X "
              "(AOSP prop=0x%X)", matchedSignalIds.front(), propValue.prop);
        return StatusCode::INVALID_ARG;
    }
    /* Extract the frame data reference from the first (and expected only) result */
    const OemVehicleHvacPlatformFrameData& frameData = range.first->second;
    /* Read the CAN frame ID from the TX frame definition */
    const uint32_t frameId = frameData.getFrameId();
    /* Read the data length code from the TX frame definition */
    const uint8_t  dlen    = frameData.getDataLen();
    /* Log the located TX frame with its CAN frame ID and DLC */
    ALOGI("Platform_HVAC [TX ENCODE StepB] TX frame found — CAN frame=0x%X dlen=%d",
          frameId, dlen);

    /* Retrieve the signal map from the located TX frame definition, shared by all
     * matched signals since they belong to the same frame */
    const auto& signalMap = frameData.getSignalData();

    /* ── Step D: Seed outFrame from TX cache (read-modify-write) ─────────────────── */
    /* Look up the TX cache for a previously transmitted frame with this ID */
    auto cacheIt = mTxCanData_map.find(frameId);
    /* Use the cached frame if available, otherwise start from a zero-filled frame */
    if (cacheIt != mTxCanData_map.end())
    {
        /* Copy the cached frame into outFrame to preserve unchanged signal bits */
        outFrame = cacheIt->second;
        /* Log the cache hit and the first two bytes for diagnostic purposes */
        ALOGI("Platform_HVAC [TX ENCODE StepD] TX cache HIT frame=0x%X — "
              "seeding outFrame from cache (data[0]=0x%02X data[1]=0x%02X ...)",
              frameId, outFrame.data[0], outFrame.data[1]);
    }
    else
    {
        /* Zero-fill outFrame to ensure no stale bits are present */
        (void)memset(&outFrame, 0, sizeof(outFrame));
        /* Set the CAN frame ID in the zero-filled frame */
        outFrame.can_id = frameId;
        /* Set the data length code in the zero-filled frame */
        outFrame.len    = dlen;
        /* Log the cache miss indicating the frame starts from zero */
        ALOGI("Platform_HVAC [TX ENCODE StepD] TX cache MISS frame=0x%X — "
              "starting from zero-filled frame", frameId);
    }

    /* ── Steps C/E/F: For each matched signal, locate its descriptor, convert the
     * property value to a raw bit value, and encode it into the shared outFrame. */
    for (const uint32_t searchPropId : matchedSignalIds)
    {
        /* ── Step C: Find signal descriptor inside the frame ─────────────────── */
        /* Search the signal map for an entry keyed by the matched signal ID */
        auto sigIt = signalMap.find(static_cast<int32_t>(searchPropId));
        /* Skip (with a log) if the signal descriptor is absent from the frame's signal map */
        if (sigIt == signalMap.end())
        {
            ALOGE("Platform_HVAC [TX ENCODE StepC] FAIL — signal=0x%X not found in "
                  "frame=0x%X signal map", searchPropId, frameId);
            return StatusCode::INVALID_ARG;
        }
        /* Capture a reference to the signal descriptor for use in subsequent steps */
        const OemVehicleHvacPlatformSignalData& sigDef = sigIt->second;
        /* Log the signal descriptor's byte range, bit range, scale, and offset */
        ALOGI("Platform_HVAC [TX ENCODE StepC] signal=0x%X descriptor found — "
              "byte[%u..%u] bit[%u..%u] scale=%.2f offset=%.2f",
              searchPropId,
              sigDef.data_start, sigDef.data_end,
              sigDef.start_bit_pos, sigDef.end_bit_pos,
              sigDef.scale, sigDef.offset);

        /* ── Step D2: Select the variant for the selector's current value ────── */
        /* Defaults to the signal's own scale, offset and map. */
        float                                  txScale  = sigDef.scale;
        float                                  txOffset = sigDef.offset;
        const unordered_map<int32_t, int32_t>* txMap    = &sigDef.value_map;
        bool                                   txHasMap = sigDef.has_value_map;

        if ((sigDef.sel_frame_id != 0U) && !sigDef.variants.empty())
        {
            /* ConvertVehiclePropValueToCanFrame() holds mLock for its
             * whole body, so mRxCanData_map is read directly here. */
            canfd_frame selFrame{};
            bool        haveSelFrame = false;
            const auto  selIt = mRxCanData_map.find(sigDef.sel_frame_id);
            if (selIt != mRxCanData_map.end())
            {
                selFrame     = selIt->second;
                haveSelFrame = true;
            }
            if (haveSelFrame)
            {
                /* Describe the selector as a signal so the ordinary bit
                 * extractor can read it */
                OemVehicleHvacPlatformSignalData selDesc{};
                selDesc.signal_id     = sigDef.signal_id;
                selDesc.data_start    = sigDef.sel_data_start;
                selDesc.data_end      = sigDef.sel_data_end;
                selDesc.start_bit_pos = sigDef.sel_start_bit_pos;
                selDesc.end_bit_pos   = sigDef.sel_end_bit_pos;

                string selFrameBits;
                string selBits;
                if ((GetdataFromCanData(selDesc, selFrame, selFrameBits, selBits)
                     == StatusCode::OK) && !selBits.empty())
                {
                    const int32_t selValue = static_cast<int32_t>(
                        extractBitsToInt64(selBits, 0,
                                           static_cast<int>(selBits.size())));
                    for (const auto& variant : sigDef.variants)
                    {
                        if (variant.sel_value != selValue)
                        {
                            continue;
                        }
                        txScale  = variant.scale;
                        txOffset = variant.offset;
                        txMap    = &variant.value_map;
                        txHasMap = variant.has_value_map;
                        ALOGI("Platform_HVAC [TX ENCODE StepD2] signal=0x%X sel=%d "
                              "-> scale=%.3f offset=%.3f map=%zu",
                              searchPropId, selValue, (double)txScale,
                              (double)txOffset, txMap->size());
                        break;
                    }
                }
            }
            else
            {
                ALOGW("Platform_HVAC [TX ENCODE StepD2] signal=0x%X selector frame "
                      "0x%X not received — using the default variant",
                      searchPropId, (unsigned)sigDef.sel_frame_id);
            }
        }

        /* ── Step E: Convert VehiclePropValue to raw uint64_t ─────────────────── */
        /* Scale/offset driven from sigDef.scale/sigDef.offset (no more hardcoded
         * * 2.0F). temperature: scale=0.5 -> raw = value / 0.5 = value * 2 (same
         * precision). scale<=0 -> raw = offset (fixed value signal, see
         * propValueToRaw()). */
        /* Convert the property value to a raw integer using the XML-configured
         * scale and offset */
        uint64_t rawValue = propValueToRaw(propValue, txScale, txOffset);
        /* Log the raw value produced by the scale/offset conversion */
        ALOGI("Platform_HVAC [TX ENCODE StepE] propValueToRaw prop=0x%X signal=0x%X "
              "scale=%.2f offset=%.2f -> rawValue=%llu",
              propValue.prop, searchPropId, sigDef.scale, sigDef.offset,
              (unsigned long long)rawValue);

        /* ── Step E2: Apply TX value map (AOSP -> DBC raw) if configured ─────── */
        /* For enum signals (e.g. HVAC_FAN_DIRECTION) the XML map= attribute stores
         * key=AOSP value, value=DBC raw — the inverse of the RX map convention.
         * If the AOSP value is absent from the map the signal is silently skipped
         * (not sent) rather than passing through the wrong raw value. */
        if (txHasMap)
        {
            const auto mapIt = txMap->find(static_cast<int32_t>(rawValue));
            if (mapIt == txMap->end())
            {
                ALOGW("Platform_HVAC [TX ENCODE StepE2] signal=0x%X AOSP value=%llu "
                      "has no TX map entry — skipping (not sent to CAN bus)",
                      searchPropId, (unsigned long long)rawValue);
                continue;
            }
            const uint64_t mappedRaw = static_cast<uint64_t>(mapIt->second);
            ALOGI("Platform_HVAC [TX ENCODE StepE2] TX map applied signal=0x%X "
                  "AOSP %llu -> DBC raw %llu",
                  searchPropId, (unsigned long long)rawValue, (unsigned long long)mappedRaw);
            rawValue = mappedRaw;
        }

        /* ── Step F: Encode bits into outFrame ────────────────────────────────── */
        /* Encode the raw value into the output frame at the signal's bit position */
        const StatusCode ret = encodeValueToFrame(sigDef, rawValue, outFrame);
        /* Return the error code immediately if the bit-level encoding failed */
        if (ret != StatusCode::OK)
        {
            ALOGE("Platform_HVAC [TX ENCODE StepF] FAIL — encodeValueToFrame failed "
                  "prop=0x%X signal=0x%X frame=0x%X rawValue=%llu",
                  propValue.prop, searchPropId, frameId, (unsigned long long)rawValue);
            return ret;
        }
        /* Log the successful encoding result with the first four data bytes */
        ALOGI("Platform_HVAC [TX ENCODE StepF] encode OK — signal=0x%X frame=0x%X dlen=%d "
              "data[0]=0x%02X data[1]=0x%02X data[2]=0x%02X data[3]=0x%02X",
              searchPropId, frameId, dlen,
              outFrame.data[0], outFrame.data[1], outFrame.data[2], outFrame.data[3]);
    }

    /* ── Step G: Update TX cache atomically while mLock is held ─────────────────── */
    {
        /* Look up the TX cache entry for this frame ID to determine insert vs update */
        auto cacheUpdateIt = mTxCanData_map.find(frameId);
        /* Update the existing cache entry if one is present */
        if (cacheUpdateIt != mTxCanData_map.end())
        {
            cacheUpdateIt->second = outFrame;
        }
        else
        {
            /* Insert a new cache entry for this frame ID */
            mTxCanData_map.emplace(frameId, outFrame);
        }
    }
    /* Log the TX cache update; the lock releases when this scope exits */
    ALOGI("Platform_HVAC [TX ENCODE StepG] TX cache updated frame=0x%X "
          "(lock released after this return)", frameId);

    return StatusCode::OK;
}

/**
 * @brief Converts a typed VehiclePropValue into a raw scaled bit value (config-driven).
 * @details This function is responsible for:
 *          - Handling the generic "fixed value signal" pattern: when
 *            scale <= 0.0F, the incoming propValue is ignored entirely and
 *            offset is returned as-is. This lets one property write drive a
 *            companion CAN signal that must always carry a constant enum
 *            (e.g. HVACFunc_Req = FTDRVTemp_JUMP) regardless of the actual
 *            value CarService sent — configured purely via XML
 *            (scale='0' offset='<N>'), no hardcoded property checks.
 *          - For BOOLEAN/INT32/INT32_VEC: returning the first int32 value
 *            plus offset as the raw value.
 *          - For FLOAT: dividing the first float value by scale and adding
 *            offset (scale=0.5 -> raw = value / 0.5 = value * 2, same as the
 *            old hardcoded * 2.0F) to produce the raw integer value.
 *          - Returning 0 with a warning for unsupported types or empty
 *            value arrays.
 *          Grep tag: Platform_HVAC [TX propValueToRaw]
 * @param propValue The VehiclePropValue to convert.
 * @param scale The scale factor to apply (XML-configured, sigDef.scale).
 * @param offset The constant offset to apply (XML-configured, sigDef.offset).
 * @return The raw value ready for bit-level encoding.
 */
uint64_t OemVehicleHvacPlatformDataParser::propValueToRaw(
        const VehiclePropValue& propValue,
        float                   scale,
        float                   offset) const
{
    /* Determine the property type to select the correct value field */
    const VehiclePropertyType type = getPropType(propValue.prop);
    /* Log the TX propValueToRaw entry with property, type, scale, and offset */
    ALOGI("Platform_HVAC [TX propValueToRaw] prop=0x%X type=%d scale=%.2f offset=%.2f",
          propValue.prop, static_cast<int>(type), scale, offset);

    /* Generic "fixed value signal" pattern: scale<=0 means ignore the incoming
     * value entirely and always encode offset as-is (e.g. HVACFunc_Req
     * companion signals configured via XML scale='0' offset='<N>'). */
    if (scale <= 0.0F)
    {
        const uint64_t raw = static_cast<uint64_t>(offset);
        ALOGI("Platform_HVAC [TX propValueToRaw] scale<=0 — fixed value signal, "
              "ignoring propValue, raw=offset=%llu", (unsigned long long)raw);
        return raw;
    }

    /* Dispatch on property type to extract and scale the appropriate value field */
    switch (type)
    {
        case VehiclePropertyType::BOOLEAN:
        /* Fall through: BOOLEAN and INT32 both return the first int32 directly */
        case VehiclePropertyType::INT32:
            /* Return the first int32 value plus offset as the raw encoded value */
            if (!propValue.value.int32Values.empty())
            {
                /* Cast the int32 to uint64 for uniform raw value representation */
                const uint64_t raw = static_cast<uint64_t>(
                        propValue.value.int32Values[0] + offset);
                /* Log the INT32/BOOL value and its raw representation */
                ALOGI("Platform_HVAC [TX propValueToRaw] INT32/BOOL value=%d offset=%.2f "
                      "-> raw=%llu",
                      propValue.value.int32Values[0], offset, (unsigned long long)raw);
                return raw;
            }
            break;
        case VehiclePropertyType::INT32_VEC:
            /* Return the first element of the int32 vector plus offset as the raw value */
            if (!propValue.value.int32Values.empty())
            {
                /* Cast the first int32 vector element to uint64 */
                const uint64_t raw = static_cast<uint64_t>(
                        propValue.value.int32Values[0] + offset);
                /* Log the INT32_VEC first element and its raw representation */
                ALOGI("Platform_HVAC [TX propValueToRaw] INT32_VEC value[0]=%d offset=%.2f "
                      "-> raw=%llu",
                      propValue.value.int32Values[0], offset, (unsigned long long)raw);
                return raw;
            }
            break;
        case VehiclePropertyType::FLOAT:
            /* Apply XML-driven scale: raw = (float_value / scale) + offset */
            /* temperature scale=0.5 -> raw = Celsius / 0.5 = Celsius * 2 */
            if (!propValue.value.floatValues.empty())
            {
                /* Divide the float value by scale and add offset for the raw integer value */
                const uint64_t raw = static_cast<uint64_t>(
                        (propValue.value.floatValues[0] / scale) + offset);
                /* Log the FLOAT value, scale, offset, and resulting raw integer */
                ALOGI("Platform_HVAC [TX propValueToRaw] FLOAT value=%.2f scale=%.2f "
                      "offset=%.2f -> raw=%llu",
                      propValue.value.floatValues[0], scale, offset,
                      (unsigned long long)raw);
                return raw;
            }
            break;
        default:
            /* Log a warning for any unsupported property type */
            ALOGW("Platform_HVAC [TX propValueToRaw] prop=0x%X unsupported type=%d -> raw=0",
                  propValue.prop, static_cast<int>(type));
            break;
    }
    /* Log a warning when the value array is empty and return zero as a safe default */
    ALOGW("Platform_HVAC [TX propValueToRaw] prop=0x%X — value array empty, returning 0",
          propValue.prop);
    return 0U;
}

/**
 * @brief Encodes a raw value into a CAN frame at the signal's bit position.
 * @details This function is responsible for:
 *          - Validating the frame's DLC (rejecting zero or > CAN-FD max).
 *          - Converting the seeded frame bytes into a flat MSB-first binary
 *            string (frameBits).
 *          - Computing the signal's bit width from its start/end byte and
 *            bit positions (handles both single-byte and multi-byte spans).
 *          - Converting rawValue into a `width`-bit binary string
 *            (valueBits).
 *          - Writing valueBits into frameBits at the signal's exact bit
 *            positions, preserving all other bits already present.
 *          - Converting frameBits back into the frame's byte array.
 *          Unchanged from the original (non-config-driven) implementation.
 *          Grep tag: Platform_HVAC [TX encodeValueToFrame]
 * @param sigDef The signal descriptor describing the target bit position.
 * @param rawValue The raw (already-scaled) value to encode.
 * @param frame The canfd_frame to encode the value into (modified in place).
 * @return StatusCode::OK on success; StatusCode::INVALID_ARG on invalid DLC/width.
 */
StatusCode OemVehicleHvacPlatformDataParser::encodeValueToFrame(
        const OemVehicleHvacPlatformSignalData& sigDef,
        uint64_t                                 rawValue,
        canfd_frame&                             frame) const
{
    /* Read the DLC (data length code) from the seeded frame */
    const uint8_t dlen = frame.len;
    /* Log the encode entry point with frame ID, DLC, signal range, and raw value */
    ALOGI("Platform_HVAC [TX encodeValueToFrame] enter — frame=0x%X dlen=%d "
          "signal byte[%u..%u] bit[%u..%u] rawValue=%llu",
          frame.can_id, dlen,
          sigDef.data_start, sigDef.data_end,
          sigDef.start_bit_pos, sigDef.end_bit_pos,
          (unsigned long long)rawValue);

    /* Reject zero-length or oversized frames (CAN-FD max 64 bytes) */
    if (dlen == 0U || dlen > HVAC_PLT_DATA_MAX_DATA_NUM)
    {
        ALOGE("Platform_HVAC [TX encodeValueToFrame] FAIL — invalid dlen=%d", dlen);
        return StatusCode::INVALID_ARG;
    }

    /* Step 1: Convert frame bytes to flat MSB-first binary string.
     * Each byte is expanded to 8 chars ('0'/'1'), MSB at the lowest index.
     * e.g. 0xC0 -> "11000000" at position byteIdx*8 in frameBits. */
    /* Allocate the frame bits string sized to hold all bytes as binary characters */
    string frameBits(static_cast<size_t>(dlen) * 8U, '0');
    /* Iterate each byte in the frame and expand it to 8 binary characters */
    for (uint8_t byteIdx = 0U; byteIdx < dlen; byteIdx++)
    {
        /* Iterate each bit within the byte from MSB (7) to LSB (0) */
        for (int bit = 7; bit >= 0; bit--)
        {
            /* flatPos = byteIdx*8 + (7-bit): MSB of byte -> index 0 of that byte slot */
            frameBits[static_cast<size_t>(byteIdx) * 8U +
                      static_cast<size_t>(7 - bit)] =
                ((frame.data[byteIdx] >> bit) & 0x01U) ? '1' : '0';
        }
    }

    /* Step 2: Calculate signal bit width from XML field descriptor.
     * sbit = start_bit_pos (MSB of the field, e.g. 7 for the whole first nibble).
     * ebit = end_bit_pos   (LSB of the field, e.g. 4 for a 4-bit field). */
    /* Record the first byte index of the signal field */
    const uint32_t startByte = sigDef.data_start;
    /* Record the last byte index of the signal field */
    const uint32_t endByte   = sigDef.data_end;
    /* Record the MSB position within the start byte */
    const uint32_t sbit      = sigDef.start_bit_pos;
    /* Record the LSB position within the end byte */
    const uint32_t ebit      = sigDef.end_bit_pos;

    /* Declare width variable; value set by single-byte or multi-byte branch below */
    uint32_t width;
    /* Calculate width differently depending on whether the signal spans one or many bytes */
    if (startByte == endByte)
    {
        /* Signal fits in a single byte: width = sbit - ebit + 1 */
        width = sbit - ebit + 1U;
    }
    else
    {
        /* Signal spans multiple bytes:
         *   bitsInFirst = sbit+1 (all bits from sbit down to bit0 of startByte)
         *   bitsInLast  = 8-ebit (all bits from bit7 of endByte down to ebit)
         *   middle bytes contribute 8 bits each */
        /* Count bits contributed by the first (start) byte of the signal */
        const uint32_t bitsInFirst = sbit + 1U;
        /* Count bits contributed by the last (end) byte of the signal */
        const uint32_t bitsInLast  = 8U - ebit;
        /* Count the number of fully spanned bytes between start and end */
        const uint32_t middleBytes = endByte - startByte - 1U;
        /* Sum contributions from first, middle, and last byte sections */
        width = bitsInFirst + (middleBytes * 8U) + bitsInLast;
    }
    /* Log the computed signal width and byte/bit boundary values */
    ALOGI("Platform_HVAC [TX encodeValueToFrame] signal width=%u bits "
          "(startByte=%u sbit=%u endByte=%u ebit=%u)",
          width, startByte, sbit, endByte, ebit);

    /* Reject a zero or impossibly wide signal width */
    if (width == 0U || width > 64U)
    {
        ALOGE("Platform_HVAC [TX encodeValueToFrame] FAIL — invalid width=%u", width);
        return StatusCode::INVALID_ARG;
    }

    /* Step 3: Convert rawValue to binary string of `width` bits */
    /* Allocate the value bits string initialized to all zeros */
    string valueBits(width, '0');
    /* Fill valueBits from LSB to MSB by testing each bit of rawValue */
    for (uint32_t i = 0U; i < width; i++)
    {
        valueBits[width - 1U - i] = ((rawValue >> i) & 1ULL) ? '1' : '0';
    }
    /* Log the raw value rendered as a binary string for diagnostic purposes */
    ALOGI("Platform_HVAC [TX encodeValueToFrame] rawValue=%llu as %u-bit binary: %s",
          (unsigned long long)rawValue, width, valueBits.c_str());

    /* Step 4: Write value bits into frameBits at the correct positions */
    /* Initialize the index into valueBits; incremented as bits are written */
    uint32_t valueIdx = 0U;
    /* Iterate each byte spanned by the signal from start byte to end byte */
    for (uint32_t byteIdx = startByte; byteIdx <= endByte; byteIdx++)
    {
        /* The highest bit in this byte is sbit for the start byte, else 7 */
        const uint32_t highBit = (byteIdx == startByte) ? sbit : 7U;
        /* The lowest bit in this byte is ebit for the end byte, else 0 */
        const uint32_t lowBit  = (byteIdx == endByte)   ? ebit : 0U;
        /* Iterate bits within this byte from the high bit down to the low bit */
        for (int32_t bit = static_cast<int32_t>(highBit);
             bit >= static_cast<int32_t>(lowBit); bit--)
        {
            /* Compute the flat bit position within the frameBits string */
            const size_t framePos = static_cast<size_t>(byteIdx) * 8U +
                                    static_cast<size_t>(7 - bit);
            /* Write the value bit to frameBits if both indices are in bounds */
            if (framePos < frameBits.size() && valueIdx < width)
            {
                frameBits[framePos] = valueBits[valueIdx];
                valueIdx++;
            }
        }
    }

    /* Step 5: Write modified bit-string back to frame bytes */
    /* Iterate each byte and reconstruct it from the modified frameBits string */
    for (uint8_t byteIdx = 0U; byteIdx < dlen; byteIdx++)
    {
        /* Initialize the reconstructed byte to zero before setting individual bits */
        uint8_t byte = 0U;
        /* Iterate each bit position and set the corresponding byte bit if '1' */
        for (int bit = 7; bit >= 0; bit--)
        {
            if (frameBits[static_cast<size_t>(byteIdx) * 8U +
                          static_cast<size_t>(7 - bit)] == '1')
            {
                byte |= static_cast<uint8_t>(1U << bit);
            }
        }
        /* Write the reconstructed byte back into the CAN frame data array */
        frame.data[byteIdx] = byte;
    }

    /* Log the encode completion with the resulting first four data bytes */
    ALOGI("Platform_HVAC [TX encodeValueToFrame] done — frame=0x%X "
          "data[0]=0x%02X data[1]=0x%02X data[2]=0x%02X data[3]=0x%02X",
          frame.can_id,
          frame.data[0], frame.data[1], frame.data[2], frame.data[3]);
    return StatusCode::OK;
}

/* ─── TX cache ──────────────────────────────────────────────────────────────── */

/**
 * @brief Reads the TX cache for a given frame ID.
 * @details This function is responsible for:
 *          - Looking up mTxCanData_map for frame_id under mLock and copying
 *            the cached frame into outFrame.
 *          - Returning HVAC_PLT_DATA_NG if no cache entry exists.
 * @param frame_id The CAN frame ID to look up.
 * @param outFrame Output cached TX frame data.
 * @return HVAC_PLT_DATA_OK on hit; HVAC_PLT_DATA_NG on miss.
 */
int OemVehicleHvacPlatformDataParser::getTxCanframeData(
        uint32_t frame_id, canfd_frame& outFrame) const
{
    /* Acquire the mutex lock to protect access to the TX cache map */
    MuxGuard lock(mLock);
    /* Search the TX cache for an entry matching the requested frame ID */
    const auto it = mTxCanData_map.find(frame_id);
    /* Return NG with a warning log if no cache entry exists for this frame */
    if (it == mTxCanData_map.end())
    {
        ALOGW("Platform_HVAC [TX cache] getTxCanframeData frame=0x%X -> MISS (NG)",
              frame_id);
        return HVAC_PLT_DATA_NG;
    }
    /* Copy the cached TX frame data into the output parameter */
    outFrame = it->second;
    /* Log the cache hit with the first two data bytes for diagnostics */
    ALOGI("Platform_HVAC [TX cache] getTxCanframeData frame=0x%X -> HIT "
          "data[0]=0x%02X data[1]=0x%02X",
          frame_id, outFrame.data[0], outFrame.data[1]);
    return HVAC_PLT_DATA_OK;
}

/* ═════════════════════════════════════════════════════════════════════════════
   RX PATH
   ═════════════════════════════════════════════════════════════════════════════ */

/**
 * @brief Detects which signals changed bits versus the RX cache.
 * @details This function is responsible for:
 *          - Looking up the cached frame for candata's frame_id; if none
 *            exists, treating every signal in the frame as changed.
 *          - Retrieving all RX signal descriptors for the frame via
 *            get_rx_signal_data_map().
 *          - For each signal (when a cache entry exists): comparing every
 *            bit in its configured range between candata and the cached
 *            frame via getDataAnalyzeInfo(), flagging it changed on the
 *            first differing bit.
 *          - Appending the signal_id of every new-or-changed signal to
 *            diff_prop_ids.
 *          Unchanged from the original (non-config-driven) implementation.
 *          Grep tag: Platform_HVAC [RX isCandatamodified]
 * @param candata The newly received CAN/CAN-FD frame.
 * @param diff_prop_ids Output vector populated with changed signal IDs.
 * @return HVAC_PLT_DATA_SAME if nothing changed; HVAC_PLT_DATA_OK otherwise.
 */
int OemVehicleHvacPlatformDataParser::isCandatamodified(
        const canfd_frame& candata,
        vector<uint32_t>&  diff_prop_ids)
{
    /* Acquire the mutex lock to protect access to the RX cache map */
    MuxGuard lock(mLock);
    /* Extract the CAN frame ID from candata, masking the error flag bits */
    const uint32_t frame_id = candata.can_id & CAN_ERR_MASK;

    /* Log the isCandatamodified entry with frame ID and DLC */
    ALOGI("Platform_HVAC [RX isCandatamodified] enter frame=0x%X dlen=%d",
          frame_id, candata.len);

    /* Clear the output vector before populating it with changed signal IDs */
    diff_prop_ids.clear();

    /* Look up the RX cache entry for this frame ID */
    const auto cacheIt = mRxCanData_map.find(frame_id);
    /* Compare against the cache only once the frame has been received: the
       entry the XML seeds is zero-filled, and a signal at 0 in the first
       frame has to be published like any other. */
    const bool hasCached = (cacheIt != mRxCanData_map.end()) &&
                           (mRxReceived.count(frame_id) != 0U);
    /* Log when there is nothing received to compare with, so all signals are treated as new */
    if (!hasCached)
    {
        ALOGI("Platform_HVAC [RX isCandatamodified] frame=0x%X — first reception, "
              "treating all signals as new/changed", frame_id);
    }

    /* Retrieve all RX signal descriptors for this frame from the configuration map */
    const vector<OemVehicleHvacPlatformSignalData> signals =
        get_rx_signal_data_map(frame_id, candata.len);
    /* Log the number of signals to be checked for this frame */
    ALOGI("Platform_HVAC [RX isCandatamodified] frame=0x%X — %zu signal(s) to check",
          frame_id, signals.size());

    /* Iterate each signal descriptor and determine whether any bits have changed */
    for (const auto& sig : signals)
    {
        /* Assume the signal is changed unless a cache comparison proves otherwise */
        bool changed = true;

        /* Perform bit-level comparison only when a previous cache entry exists */
        if (hasCached)
        {
            /* Declare output variables for the signal's flat bit range and width */
            uint32_t startpos = 0U, endpos = 0U, width = 0U;
            /* Compute the signal's flat bit range; proceed only on success */
            if (getDataAnalyzeInfo(sig, &startpos, &endpos, &width) == StatusCode::OK)
            {
                /* Start assuming no change; set to true on the first differing bit */
                changed = false;
                /* Compare each flat bit position between the new frame and the cache */
                for (uint32_t flatPos = startpos; flatPos < endpos; flatPos++)
                {
                    /* Compute the byte index from the flat bit position */
                    const uint32_t byteIdx   = flatPos / 8U;
                    /* Compute the bit position within the byte */
                    const uint32_t bitInByte = 7U - (flatPos % 8U);
                    /* Stop comparing if the byte index exceeds the maximum data size */
                    if (byteIdx >= HVAC_PLT_DATA_MAX_DATA_NUM)
                    {
                        break;
                    }
                    /* Extract the corresponding bit from the newly received frame */
                    const uint8_t newBit    =
                        (candata.data[byteIdx]         >> bitInByte) & 0x01U;
                    /* Extract the corresponding bit from the cached frame */
                    const uint8_t cachedBit =
                        (cacheIt->second.data[byteIdx] >> bitInByte) & 0x01U;
                    /* Mark the signal as changed on the first differing bit */
                    if (newBit != cachedBit)
                    {
                        /* Log which flat bit position caused the change detection */
                        ALOGI("Platform_HVAC [RX isCandatamodified] signal=0x%X CHANGED "
                              "at flatPos=%u (byte=%u bit=%u) new=%u cached=%u",
                              (unsigned)sig.signal_id, flatPos,
                              byteIdx, bitInByte, newBit, cachedBit);
                        changed = true;
                        break;
                    }
                }
                /* Log that the signal was found to be identical to the cache */
                if (!changed)
                {
                    ALOGV("Platform_HVAC [RX isCandatamodified] signal=0x%X UNCHANGED "
                          "(bits [%u..%u) identical to cache)",
                          (unsigned)sig.signal_id, startpos, endpos);
                }
            }
        }

        /* Append the signal ID to the output vector if a change was detected */
        if (changed)
        {
            diff_prop_ids.push_back(static_cast<uint32_t>(sig.signal_id));
        }
    }

    /* Log the total number of changed signals and the overall modification result */
    ALOGI("Platform_HVAC [RX isCandatamodified] frame=0x%X -> %zu signal(s) changed "
          "result=%s",
          frame_id, diff_prop_ids.size(),
          diff_prop_ids.empty() ? "SAME (no update needed)" : "MODIFIED");
    /* Return SAME if no signals changed, OK otherwise */
    return diff_prop_ids.empty() ? HVAC_PLT_DATA_SAME : HVAC_PLT_DATA_OK;
}

/**
 * @brief Resolves all AOSP property IDs mapped to a given CAN frame.
 * @details This function is responsible for:
 *          - Calling get_rx_signal_data_map(can_id, data_dlc) and appending
 *            each returned signal's signal_id to prop_ids.
 * @param can_id The CAN frame ID to resolve.
 * @param data_dlc The DLC of the received frame.
 * @param prop_ids Output vector populated with resolved property IDs.
 * @return The number of property IDs found.
 */
int OemVehicleHvacPlatformDataParser::getpropidfromCanid(
        uint32_t can_id, uint8_t data_dlc, vector<uint32_t>& prop_ids)
{
    /* Log the getpropidfromCanid call with frame ID and DLC */
    ALOGI("Platform_HVAC [RX getpropidfromCanid] frame=0x%X dlc=%d",
          can_id, data_dlc);
    /* Retrieve all RX signal descriptors for this frame and DLC */
    const auto signals = get_rx_signal_data_map(can_id, data_dlc);
    /* Append each signal's ID to the output property ID vector */
    for (const auto& sig : signals)
    {
        prop_ids.push_back(static_cast<uint32_t>(sig.signal_id));
    }
    /* Log the total number of property IDs resolved for this frame */
    ALOGI("Platform_HVAC [RX getpropidfromCanid] frame=0x%X -> %zu prop_id(s)",
          can_id, prop_ids.size());
    /* Return the count of property IDs found */
    return static_cast<int>(prop_ids.size());
}

/**
 * @brief Retrieves all RX signal descriptors for a given frame.
 * @details This function is responsible for:
 *          - Iterating mRxFrameData_map's equal_range for frame_id and
 *            collecting every signal descriptor from each matching frame's
 *            signal map into the result vector.
 * @param frame_id The CAN frame ID to look up signals for.
 * @return A vector of matching OemVehicleHvacPlatformSignalData descriptors.
 */
vector<OemVehicleHvacPlatformSignalData>
OemVehicleHvacPlatformDataParser::get_rx_signal_data_map(uint32_t frame_id,
                                                          uint8_t  /*len*/)
{
    /* Declare the result vector to accumulate matching signal descriptors */
    vector<OemVehicleHvacPlatformSignalData> result;
    /* Look up the equal_range for this frame ID in the RX frame data map */
    auto range = mRxFrameData_map.equal_range(frame_id);
    /* Iterate each matching frame entry and collect all its signal descriptors */
    for (auto it = range.first; it != range.second; ++it)
    {
        /* Iterate all signals within this RX frame entry and append to result */
        for (const auto& sig : it->second.getSignalData())
        {
            result.push_back(sig.second);
        }
    }
    /* Log the number of signal descriptors found for this frame */
    ALOGI("Platform_HVAC [RX get_rx_signal_data_map] frame=0x%X -> %zu signal(s)",
          frame_id, result.size());
    return result;
}

/**
 * @brief Retrieves the signal descriptor for a (frame_id, signal_id) pair.
 * @details This function is responsible for:
 *          - Validating data_config is non-null.
 *          - Iterating mRxFrameData_map's equal_range for frame_id and
 *            searching each matching frame's signal map for prop_id.
 *          - Copying the matching descriptor into *data_config on success.
 * @param frame_id The CAN frame ID the signal belongs to.
 * @param prop_id The AOSP property ID (or signal ID) to look up.
 * @param data_config Output signal descriptor to populate.
 * @return StatusCode::OK if found; StatusCode::INVALID_ARG otherwise.
 */
StatusCode OemVehicleHvacPlatformDataParser::get_signal_data_config(
        uint32_t                          frame_id,
        uint32_t                          prop_id,
        OemVehicleHvacPlatformSignalData* data_config)
{
    /* Log the signal config lookup with the frame and signal identifiers */
    ALOGI("Platform_HVAC [RX get_signal_data_config] frame=0x%X signal=0x%X",
          frame_id, prop_id);
    /* Return INVALID_ARG immediately if the output pointer is null */
    if (data_config == nullptr)
    {
        ALOGE("Platform_HVAC [RX get_signal_data_config] FAIL — null data_config ptr");
        return StatusCode::INVALID_ARG;
    }
    /* Look up the equal_range for this frame ID in the RX frame data map */
    auto range = mRxFrameData_map.equal_range(frame_id);
    /* Iterate each matching frame entry and search its signal map for the property ID */
    for (auto it = range.first; it != range.second; ++it)
    {
        /* Retrieve the signal map from this RX frame entry */
        const auto& sigMap = it->second.getSignalData();
        /* Search for the signal entry keyed by the requested property ID */
        const auto  sigIt  = sigMap.find(static_cast<int32_t>(prop_id));
        /* Copy the signal descriptor into the output parameter if found */
        if (sigIt != sigMap.end())
        {
            *data_config = sigIt->second;
            /* Log the found signal descriptor with its full configuration details */
            ALOGI("Platform_HVAC [RX get_signal_data_config] FOUND signal=0x%X "
                  "aosp_prop=0x%X area=%d scale=%.2f "
                  "byte[%u..%u] bit[%u..%u]",
                  prop_id,
                  (unsigned)data_config->aosp_prop_id,
                  data_config->area_id,
                  data_config->scale,
                  data_config->data_start, data_config->data_end,
                  data_config->start_bit_pos, data_config->end_bit_pos);
            return StatusCode::OK;
        }
    }
    /* Log an error when no matching signal descriptor is found */
    ALOGE("Platform_HVAC [RX get_signal_data_config] NOT FOUND frame=0x%X signal=0x%X",
          frame_id, prop_id);
    return StatusCode::INVALID_ARG;
}

/**
 * @brief Decodes a single signal from a raw CAN frame into VehiclePropData (config-driven).
 * @details This function is responsible for:
 *          - Validating area_id is non-null.
 *          - Extracting the signal's bit range from candata via
 *            GetdataFromCanData() (unchanged extraction logic).
 *          - Passing the full signalData to getHvacData() so it can use
 *            aosp_prop_id, area_id, and scale directly without any
 *            hardcoded proxy lookups.
 *          Grep tag: Platform_HVAC [RX ConvertCanFrameToVehiclePropValue]
 * @param signalData The signal descriptor describing bit position and scale.
 * @param candata The raw received CAN/CAN-FD frame.
 * @param outPropData Output VehiclePropData populated with the decoded value.
 * @param area_id Output array populated with the resolved area ID(s).
 * @return StatusCode::OK on success; an error code on failure.
 */
StatusCode OemVehicleHvacPlatformDataParser::ConvertCanFrameToVehiclePropValue(
        const OemVehicleHvacPlatformSignalData& signalData,
        const canfd_frame&                      candata,
        VehiclePropData&                        outPropData,
        int32_t*                                area_id)
{
    /* Return INVALID_ARG immediately if the area_id output pointer is null */
    if (area_id == nullptr)
    {
        ALOGE("Platform_HVAC [RX ConvertCanFrameToVehiclePropValue] FAIL — null area_id");
        return StatusCode::INVALID_ARG;
    }

    /* Extract the CAN frame ID from candata, masking the error flag bits */
    const uint32_t frameId = candata.can_id & CAN_ERR_MASK;
    /* Log the decode entry point with frame, signal, property, area, and scale */
    ALOGI("Platform_HVAC [RX ConvertCanFrameToVehiclePropValue] enter "
          "frame=0x%X signal=0x%X aosp_prop=0x%X area=%d scale=%.2f",
          frameId, (unsigned)signalData.signal_id,
          (unsigned)signalData.aosp_prop_id,
          signalData.area_id, signalData.scale);

    /* Declare strings to receive the full frame bits and the extracted signal bits */
    string canPropData;
    string sPropValue;
    /* Extract the signal's bit range from the CAN frame payload */
    const StatusCode ret = GetdataFromCanData(signalData, candata,
                                              canPropData, sPropValue);
    /* Return the error code immediately if bit extraction failed */
    if (ret != StatusCode::OK)
    {
        ALOGE("Platform_HVAC [RX ConvertCanFrameToVehiclePropValue] FAIL — "
              "GetdataFromCanData returned error for signal=0x%X",
              (unsigned)signalData.signal_id);
        return ret;
    }
    /* Log the successful bit extraction with the raw binary string result */
    ALOGI("Platform_HVAC [RX ConvertCanFrameToVehiclePropValue] bit extract OK "
          "signal=0x%X sPropValue(bits)=\"%s\"",
          (unsigned)signalData.signal_id, sPropValue.c_str());

    /* Pass full signalData (not just prop_id) — getHvacData uses aosp_prop_id,
     * area_id, and scale directly without hardcoded proxy lookups. */
    /* Delegate to getHvacData to produce the final typed, scaled property value */
    return getHvacData(frameId, signalData, outPropData, sPropValue, area_id);
}

/**
 * @brief Extracts a signal's raw bit string from a CAN frame's payload.
 * @details This function is responsible for:
 *          - Computing the signal's flat bit range via getDataAnalyzeInfo().
 *          - Validating the frame's DLC (rejecting zero or oversized frames).
 *          - Building an MSB-first binary string of the full frame payload
 *            into canPropData.
 *          - Validating the computed bit range is within bounds, then
 *            extracting it as a substring into sPropValue.
 *          Unchanged from the original (non-config-driven) implementation.
 *          Grep tag: Platform_HVAC [RX GetdataFromCanData]
 * @param signalData The signal descriptor describing the bit range.
 * @param candata The raw received CAN/CAN-FD frame.
 * @param canPropData Output full-frame binary string.
 * @param sPropValue Output extracted signal bit-range substring.
 * @return StatusCode::OK on success; StatusCode::INVALID_ARG on invalid DLC/range.
 */
StatusCode OemVehicleHvacPlatformDataParser::GetdataFromCanData(
        const OemVehicleHvacPlatformSignalData& signalData,
        const canfd_frame&                      candata,
        string&                                 canPropData,
        string&                                 sPropValue)
{
    /* Initialize the flat bit range output variables to zero before use */
    uint32_t startpos = 0U;
    uint32_t endpos   = 0U;
    uint32_t width    = 0U;

    /* Log the GetdataFromCanData entry with signal and frame identifiers */
    ALOGI("Platform_HVAC [RX GetdataFromCanData] signal=0x%X frame=0x%X dlc=%d",
          (unsigned)signalData.signal_id, candata.can_id & CAN_ERR_MASK, candata.len);

    /* Compute the signal's flat bit range from its byte/bit descriptor */
    StatusCode ret = getDataAnalyzeInfo(signalData, &startpos, &endpos, &width);
    /* Return the error code immediately if the bit range computation failed */
    if (ret != StatusCode::OK)
    {
        ALOGE("Platform_HVAC [RX GetdataFromCanData] getDataAnalyzeInfo failed "
              "signal=0x%X", (unsigned)signalData.signal_id);
        return ret;
    }
    /* Log the computed flat bit range and width for diagnostic purposes */
    ALOGI("Platform_HVAC [RX GetdataFromCanData] signal=0x%X flat pos [%u..%u) "
          "width=%u",
          (unsigned)signalData.signal_id, startpos, endpos, width);

    /* Read the DLC from the received CAN frame */
    const uint8_t dlen = candata.len;
    /* Reject zero-length or oversized DLC values */
    if (dlen == 0U || dlen > HVAC_PLT_DATA_MAX_DATA_NUM)
    {
        ALOGE("Platform_HVAC [RX GetdataFromCanData] invalid dlen=%d", dlen);
        return StatusCode::INVALID_ARG;
    }
    /* Clear the output string before building the full frame binary representation */
    canPropData.clear();
    /* Iterate each byte in the frame and append its 8 binary characters MSB-first */
    for (uint8_t byteIdx = 0U; byteIdx < dlen; byteIdx++)
    {
        /* Iterate each bit from MSB (7) to LSB (0) and append '1' or '0' */
        for (int bit = 7; bit >= 0; bit--)
        {
            canPropData += ((candata.data[byteIdx] >> bit) & 0x01U) ? '1' : '0';
        }
    }

    /* Validate that the computed bit range lies within the constructed binary string */
    if (startpos >= canPropData.size() || endpos > canPropData.size() ||
        startpos >= endpos)
    {
        ALOGE("Platform_HVAC [RX GetdataFromCanData] FAIL — bit range [%u..%u) "
              "out of bounds (frameBits len=%zu)",
              startpos, endpos, canPropData.size());
        return StatusCode::INVALID_ARG;
    }

    /* Extract the signal's bit-range substring from the full frame binary string */
    sPropValue = canPropData.substr(startpos, endpos - startpos);
    /* Log the extracted binary substring for diagnostic purposes */
    ALOGI("Platform_HVAC [RX GetdataFromCanData] signal=0x%X extracted bits=\"%s\"",
          (unsigned)signalData.signal_id, sPropValue.c_str());
    return StatusCode::OK;
}

/**
 * @brief Computes the byte range and bit width for a signal.
 * @details This function is responsible for:
 *          - Converting the signal's byte/bit field descriptor into a flat
 *            [startpos, endpos) half-open interval in the MSB-first bit
 *            string, using the formula flatBit = byteIndex*8 + (7 -
 *            bitWithinByte) (same mapping used by encodeValueToFrame): MSB
 *            of byte 0 is flatBit 0, LSB of byte 0 is flatBit 7.
 *          - startpos = startByte*8 + (7 - sbit) (first bit of the signal,
 *            MSB end); endpos = endByte*8 + (7 - ebit) + 1 (one past the
 *            last bit, LSB end). Example: byte0 bits[7:6] -> startpos=0,
 *            endpos=2 (2-bit field).
 *          - Validating endpos > startpos and computing width = endpos -
 *            startpos.
 * @param signalData The signal descriptor to analyze.
 * @param startpos Output starting flat bit position (inclusive).
 * @param endpos Output ending flat bit position (exclusive).
 * @param width Output bit width of the signal.
 * @return StatusCode::OK on success; StatusCode::INVALID_ARG if endpos <= startpos.
 */
StatusCode OemVehicleHvacPlatformDataParser::getDataAnalyzeInfo(
        const OemVehicleHvacPlatformSignalData& signalData,
        uint32_t* startpos, uint32_t* endpos, uint32_t* width) const
{
    /* Extract the byte index of the signal's MSB from the descriptor */
    const uint32_t startByte = signalData.data_start;
    /* Extract the byte index of the signal's LSB from the descriptor */
    const uint32_t endByte   = signalData.data_end;
    /* Extract the bit position of the MSB within startByte (7 = highest bit) */
    const uint32_t sbit      = signalData.start_bit_pos;
    /* Extract the bit position of the LSB within endByte (0 = lowest bit) */
    const uint32_t ebit      = signalData.end_bit_pos;

    /* Convert to flat MSB-first positions */
    /* Compute the inclusive start flat bit position from byte and bit coordinates */
    *startpos = startByte * 8U + (7U - sbit);
    /* Compute the exclusive end flat bit position from byte and bit coordinates */
    *endpos   = endByte   * 8U + (7U - ebit) + 1U;

    /* Sanity check: endpos must be strictly after startpos */
    if (*endpos <= *startpos)
    {
        ALOGE("Platform_HVAC [getDataAnalyzeInfo] FAIL — endpos(%u) <= startpos(%u) "
              "for signal=0x%X", *endpos, *startpos, (unsigned)signalData.signal_id);
        return StatusCode::INVALID_ARG;
    }
    /* Compute the total bit width of this signal from the validated range */
    *width = *endpos - *startpos;
    return StatusCode::OK;
}

/**
 * @brief Computes the starting bit address of a signal within a frame.
 * @details This function is responsible for:
 *          - Translating signalData's byte/bit configuration
 *            (data_start*8 + (7 - start_bit_pos)) into a single absolute
 *            starting flat bit position.
 * @param signalData The signal descriptor to analyze.
 * @param startpos Output absolute starting bit position.
 * @return StatusCode::OK always.
 */
StatusCode OemVehicleHvacPlatformDataParser::getcandatastartaddr(
        const OemVehicleHvacPlatformSignalData& signalData,
        uint32_t* startpos) const
{
    /* Compute the absolute starting flat bit position from byte and bit coordinates */
    *startpos = signalData.data_start * 8U + (7U - signalData.start_bit_pos);
    return StatusCode::OK;
}

/**
 * @brief Builds a binary bit-mask string for a signal's bit range.
 * @details This function is responsible for:
 *          - Calling getDataAnalyzeInfo() to determine the signal's flat
 *            bit range.
 *          - Constructing a fixed-length mask string of '0' characters and
 *            setting '1' at every position within the signal's bit range.
 * @param signalData The signal descriptor describing the bit range.
 * @return The constructed bit-mask string.
 */
string OemVehicleHvacPlatformDataParser::make_bit_mask(
        const OemVehicleHvacPlatformSignalData& signalData)
{
    /* Initialize the flat bit range output variables to zero before the call */
    uint32_t startpos = 0U;
    uint32_t endpos   = 0U;
    uint32_t width    = 0U;
    /* Compute the signal's flat bit range; result is used to set mask positions */
    (void)getDataAnalyzeInfo(signalData, &startpos, &endpos, &width);
    /* Allocate the mask string initialized to all '0' characters */
    string mask(HVAC_PLT_DATA_MAX_BIT_NUM, '0');
    /* Set each bit position within the signal's range to '1' in the mask string */
    for (uint32_t i = startpos; i < endpos && i < HVAC_PLT_DATA_MAX_BIT_NUM; i++)
    {
        mask[i] = '1';
    }
    return mask;
}

/**
 * @brief Converts a binary substring into a 64-bit unsigned integer.
 * @details This function is responsible for:
 *          - Iterating length bits starting at startBit within
 *            binaryString, shifting a running result left and OR-ing in
 *            each bit's value.
 * @param binaryString The source binary string (MSB-first).
 * @param startBit The starting bit offset within binaryString.
 * @param length The number of bits to extract.
 * @return The extracted value as a uint64_t.
 */
uint64_t OemVehicleHvacPlatformDataParser::extractBitsToInt64(
        const string& binaryString, int startBit, int length) const
{
    /* Initialize the accumulator to zero before processing any bits */
    uint64_t result = 0U;
    /* Iterate each bit in the specified range and accumulate the binary value */
    for (int i = 0; i < length; i++)
    {
        /* Compute the absolute index into binaryString for this bit */
        const size_t idx = static_cast<size_t>(startBit + i);
        /* Shift result left by one and OR in the current bit's value */
        if (idx < binaryString.size() && binaryString[idx] == '1')
        {
            result = (result << 1U) | 1ULL;
        }
        else
        {
            result <<= 1U;
        }
    }
    /* Log the extracted value with its source string, start, and length */
    ALOGI("Platform_HVAC [RX extractBitsToInt64] bits=\"%s\" start=%d len=%d -> %llu",
          binaryString.c_str(), startBit, length, (unsigned long long)result);
    return result;
}

/**
 * @brief Converts a raw decoded bit value into a typed, scaled VehiclePropData (config-driven).
 * @details This function is responsible for:
 *          - Guarding against a zero/negative scale (defaults to 1.0).
 *          - For BOOLEAN/INT32/INT32_VEC: storing value directly as an
 *            int32 into propData.
 *          - For FLOAT/FLOAT_VEC: storing value * scale as a float
 *            (scale=0.5 -> float = raw * 0.5 = raw / 2, same result as the
 *            old hardcoded raw / 2.0F).
 *          - For INT64/INT64_VEC: storing value directly as an int64.
 *          - Returning INVALID_ARG for unsupported types.
 *          Grep tag: Platform_HVAC [RX setPropValue]
 * @param data_type The VehiclePropertyType describing which value field to fill.
 * @param value The raw decoded bit value.
 * @param scale The scale factor to apply.
 * @param propData Output VehiclePropData to populate.
 * @return StatusCode::OK on success; StatusCode::INVALID_ARG on unsupported type.
 */
StatusCode OemVehicleHvacPlatformDataParser::setPropValue(
        VehiclePropertyType data_type,
        uint64_t            value,
        float               scale,
        float               offset,
        VehiclePropData&    propData) const
{
    /* Log the setPropValue entry with type, raw value, scale and offset */
    ALOGI("Platform_HVAC [RX setPropValue] type=%d raw=%llu scale=%.2f offset=%.2f",
          static_cast<int>(data_type), (unsigned long long)value, scale, offset);

    /* Guard against zero scale to prevent incorrect scaling results */
    if (scale <= 0.0F)
    {
        ALOGW("Platform_HVAC [RX setPropValue] scale=%.2f is invalid — using 1.0", scale);
        /* Use safe default scale of 1.0 to avoid incorrect scaling */
        scale = 1.0F;
    }

    /* Dispatch on property type to store the value in the correct field */
    switch (data_type)
    {
        case VehiclePropertyType::BOOLEAN:
        /* Fall through: BOOLEAN, INT32, and INT32_VEC all store directly as int32 */
        case VehiclePropertyType::INT32:
        case VehiclePropertyType::INT32_VEC:
            /* Store the raw value directly as an int32 in propData */
            propData.setInt32Values(static_cast<int32_t>(value));
            /* Log the stored INT32 value for diagnostic purposes */
            ALOGI("Platform_HVAC [RX setPropValue] -> INT32 value=%d",
                  static_cast<int32_t>(value));
            break;
        case VehiclePropertyType::FLOAT:
        /* Fall through: FLOAT and FLOAT_VEC both apply scale and offset */
        case VehiclePropertyType::FLOAT_VEC:
            /* XML-driven: float_value = (raw * scale) + offset, which is the
             * formula the signal-conf schema documents for RX. offset
             * defaults to 0.0 when the attribute is absent, so every signal
             * that does not set it decodes exactly as before.
             * temperature scale=0.5 -> float = raw * 0.5 = raw / 2
             * cabin sensor scale=1.0 offset=-30 -> raw 0 = -30 degC */
            /* Scale the raw value, add the offset, and store as a float */
            propData.setFloatValues(
                    (static_cast<float>(value) * scale) + offset);
            /* Log the resulting float value, raw integer, scale and offset */
            ALOGI("Platform_HVAC [RX setPropValue] -> FLOAT value=%.2f "
                  "(raw=%llu x scale=%.2f + offset=%.2f)",
                  (static_cast<float>(value) * scale) + offset,
                  (unsigned long long)value, scale, offset);
            break;
        case VehiclePropertyType::INT64:
        /* Fall through: INT64 and INT64_VEC both store directly as int64 */
        case VehiclePropertyType::INT64_VEC:
            /* Store the raw value directly as an int64 in propData */
            propData.setInt64Values(static_cast<int64_t>(value));
            /* Log the stored INT64 value for diagnostic purposes */
            ALOGI("Platform_HVAC [RX setPropValue] -> INT64 value=%lld",
                  static_cast<long long>(value));
            break;
        default:
            /* Log an error for any unsupported property type and return INVALID_ARG */
            ALOGE("Platform_HVAC [RX setPropValue] FAIL — unsupported type=%d",
                  static_cast<int>(data_type));
            return StatusCode::INVALID_ARG;
    }
    return StatusCode::OK;
}

/**
 * @brief Resolves a decoded raw signal value into an AOSP property/area (config-driven).
 * @details This function is responsible for:
 *          - Receiving the full OemVehicleHvacPlatformSignalData struct
 *            (instead of a raw prop_id integer) and using
 *            signalData.aosp_prop_id / signalData.area_id directly — no
 *            hardcoded proxy constant checks. This eliminates the old
 *            pattern of `if (prop_id == HVAC_PLT_PSN_TEMP_PROXY_ID) {
 *            resolved_prop = HVAC_TEMPERATURE_SET; ... }` /
 *            `HVAC_PLT_DRV_TEMP_PROXY_ID` checks, since the XML already
 *            encodes e.g. signal 0x15600504 -> aosp_prop_id=0x15600503
 *            (HVAC_TEMPERATURE_SET), area_id=68 (RIGHT); signal 0x15600503
 *            -> same prop, area_id=49 (LEFT); signal 0x15200505 ->
 *            aosp_prop_id=0x15200505 (HVAC_AC_ON), area_id=117 (ALL), etc.
 *          - Setting propData's prop field and area_id[0] from the resolved
 *            values.
 *          - Extracting the raw bit value from prop_value via
 *            extractBitsToInt64().
 *          - Calling setPropValue() with signalData.scale and .offset to produce the
 *            final typed, scaled value.
 *          Grep tag: Platform_HVAC [RX getHvacData]
 * @param canframe_id The CAN frame ID the signal was decoded from (unused).
 * @param signalData The signal descriptor carrying aosp_prop_id/area_id/scale.
 * @param propData Output VehiclePropData to populate.
 * @param prop_value The raw decoded bit-range value as a binary string.
 * @param area_id Output array populated with the resolved area ID(s).
 * @return StatusCode::OK on success; StatusCode::INVALID_ARG if prop_value is empty.
 */
StatusCode OemVehicleHvacPlatformDataParser::getHvacData(
        uint32_t                                 canframe_id,
        const OemVehicleHvacPlatformSignalData&  signalData,
        VehiclePropData&                         propData,
        const string&                            prop_value,
        int32_t*                                 area_id)
{
    /* Suppress the unused canframe_id parameter warning */
    (void)canframe_id;

    /* Use aosp_prop_id and area_id directly from the signalData struct.
     * These are populated by the XML parser from aosp_prop= and area= attributes. */
    /* Resolve the AOSP property ID directly from the signal descriptor */
    const int32_t resolved_prop = signalData.aosp_prop_id;
    /* Resolve the area ID directly from the signal descriptor */
    const int32_t resolved_area = signalData.area_id;

    /* Log the resolved property and area with signal, scale, and raw bits */
    ALOGI("Platform_HVAC [RX getHvacData] signal=0x%X -> resolved_prop=0x%X "
          "area=%d scale=%.2f bits=\"%s\"",
          (unsigned)signalData.signal_id,
          resolved_prop, resolved_area,
          signalData.scale, prop_value.c_str());

    /* Set the resolved AOSP property ID in the output prop data struct */
    propData.setProp(resolved_prop);
    /* Set the resolved area ID in the first element of the area_id output array */
    area_id[0] = resolved_area;

    /* Compute the bit width from the length of the extracted binary string */
    const uint32_t width = static_cast<uint32_t>(prop_value.size());
    /* Return INVALID_ARG if the prop_value string is empty */
    if (width == 0U)
    {
        ALOGE("Platform_HVAC [RX getHvacData] FAIL — empty prop_value string "
              "for signal=0x%X", (unsigned)signalData.signal_id);
        return StatusCode::INVALID_ARG;
    }

    /* Extract the raw integer value from the binary bit-range string */
    uint64_t rawValue =
        extractBitsToInt64(prop_value, 0, static_cast<int>(width));
    /* Log the extracted raw integer value with its signal ID and bit width */
    ALOGI("Platform_HVAC [RX getHvacData] signal=0x%X raw=%llu width=%u",
          (unsigned)signalData.signal_id,
          (unsigned long long)rawValue, width);

    /* Select the scale, offset and value_map that apply for the selector
     * signal's current value, defaulting to the signal's own. */
    float                                  activeScale  = signalData.scale;
    float                                  activeOffset = signalData.offset;
    const unordered_map<int32_t, int32_t>* activeMap    = &signalData.value_map;
    bool                                   activeHasMap = signalData.has_value_map;

    if ((signalData.sel_frame_id != 0U) && !signalData.variants.empty())
    {
        /* Copy the selector's cached frame out from under the lock */
        canfd_frame selFrame{};
        bool        haveSelFrame = false;
        {
            /* getHvacData()'s only caller, ConvertCanFrameToVehiclePropValue(),
             * does not hold mLock, so it is taken here. */
            MuxGuard lock(mLock);
            const auto selIt = mRxCanData_map.find(signalData.sel_frame_id);
            if (selIt != mRxCanData_map.end())
            {
                selFrame     = selIt->second;
                haveSelFrame = true;
            }
        }

        if (!haveSelFrame)
        {
            ALOGW("Platform_HVAC [RX getHvacData] signal=0x%X selector frame "
                  "0x%X not received — using the default variant",
                  (unsigned)signalData.signal_id,
                  (unsigned)signalData.sel_frame_id);
        }
        else
        {
            /* Describe the selector as a signal so the ordinary bit
             * extractor can read it */
            OemVehicleHvacPlatformSignalData selDesc{};
            selDesc.signal_id     = signalData.signal_id;
            selDesc.data_start    = signalData.sel_data_start;
            selDesc.data_end      = signalData.sel_data_end;
            selDesc.start_bit_pos = signalData.sel_start_bit_pos;
            selDesc.end_bit_pos   = signalData.sel_end_bit_pos;

            string selFrameBits;
            string selBits;
            const StatusCode selRet =
                GetdataFromCanData(selDesc, selFrame, selFrameBits, selBits);
            if ((selRet != StatusCode::OK) || selBits.empty())
            {
                ALOGW("Platform_HVAC [RX getHvacData] signal=0x%X selector read "
                      "failed on frame 0x%X — using the default variant",
                      (unsigned)signalData.signal_id,
                      (unsigned)signalData.sel_frame_id);
            }
            else
            {
                const int32_t selValue = static_cast<int32_t>(extractBitsToInt64(
                        selBits, 0, static_cast<int>(selBits.size())));
                bool matched = false;
                /* First variant whose sel_value matches wins */
                for (const auto& variant : signalData.variants)
                {
                    if (variant.sel_value != selValue)
                    {
                        continue;
                    }
                    activeScale  = variant.scale;
                    activeOffset = variant.offset;
                    activeMap    = &variant.value_map;
                    activeHasMap = variant.has_value_map;
                    matched      = true;
                    ALOGI("Platform_HVAC [RX getHvacData] signal=0x%X sel=%d "
                          "-> scale=%.3f offset=%.3f map=%zu",
                          (unsigned)signalData.signal_id, selValue,
                          (double)activeScale, (double)activeOffset,
                          activeMap->size());
                    break;
                }
                if (!matched)
                {
                    ALOGW("Platform_HVAC [RX getHvacData] signal=0x%X sel=%d "
                          "matches no variant — using the default variant",
                          (unsigned)signalData.signal_id, selValue);
                }
            }
        }
    }

    /* Discrete value-translation (new 2026-07-10): for enum signals whose raw
     * OEM value has no linear relationship to the AOSP enum (e.g. HVACMode_Sts
     * DBC values 0-12 vs VehicleHvacFanDirection bitmask 1-7), the XML map=
     * attribute supplies an explicit raw->AOSP lookup table. Any raw value not
     * present in the table is intentionally discarded (not published to
     * AOSP) rather than passed through or approximated to a "nearest" value. */
    /* Check whether this signal has an explicit value translation map */
    if (activeHasMap)
    {
        /* Look up the raw value in the active variant's translation map */
        const auto it = activeMap->find(static_cast<int32_t>(rawValue));
        /* Discard the signal if its raw value is absent from the map */
        if (it == activeMap->end())
        {
            ALOGW("Platform_HVAC [RX getHvacData] signal=0x%X raw=%llu has no "
                  "entry in map= — discarding (not published to AOSP)",
                  (unsigned)signalData.signal_id, (unsigned long long)rawValue);
            return StatusCode::NOT_AVAILABLE;
        }
        /* Replace rawValue with the mapped AOSP-side value from the translation table */
        rawValue = static_cast<uint64_t>(it->second);
        /* Log the translated value after applying the map */
        ALOGI("Platform_HVAC [RX getHvacData] signal=0x%X mapped raw->aosp=%llu",
              (unsigned)signalData.signal_id, (unsigned long long)rawValue);
    }

    /* Key-event companion payload (new): generic, XML-driven INT32_VEC
     * 3-tuple builder for signals carrying a keycode= attribute (e.g.
     * HW_KEY_INPUT's [action, keyCode, displayId] contract). Keyed purely on
     * signalData.keycode >= 0 — NOT on resolved_prop or signal_id — so it
     * applies uniformly to any current/future key-event signal declared in
     * XML, with zero per-button/per-property C++ logic. Bypasses
     * setPropValue()'s single-value INT32_VEC path (used by every other
     * property) since this needs three values pushed in order. */
    if (signalData.keycode >= 0)
    {
        /* CAN bit convention (per XML/DBC): 1 = pressed, 0 = released.
         * Android HW_KEY_INPUT action convention: 0 = ACTION_DOWN, 1 = ACTION_UP. */
        const int32_t action = (rawValue != 0ULL) ? 0 : 1;
        /* displayId: 0 = main display (no per-signal XML field needed yet) */
        propData.setInt32Values(action);
        propData.setInt32Values(signalData.keycode);
        propData.setInt32Values(0);
        ALOGI("Platform_HVAC [RX getHvacData] signal=0x%X key-event action=%d "
              "keycode=%d -> prop=0x%X", (unsigned)signalData.signal_id,
              action, signalData.keycode, resolved_prop);
        return StatusCode::OK;
    }

    /* Determine the VehiclePropertyType of the resolved AOSP property */
    const VehiclePropertyType dataType = getPropType(resolved_prop);
    /* Decode a float as (raw * scale) + offset, the formula the schema
     * documents, so offset= applies on dir='in' as well as on TX. */
    /* Convert the raw value to a typed, scaled property value using the XML
     * scale and offset */
    return setPropValue(dataType, rawValue, activeScale,
                        activeOffset, propData);
}

/**
 * @brief Copies a decoded value from VehiclePropData into a VehiclePropValue.
 * @details This function is responsible for:
 *          - Validating outValue is non-null.
 *          - For BOOLEAN/INT32/INT32_VEC: copying propData's int32Values
 *            vector into outValue->value.int32Values.
 *          - For FLOAT/FLOAT_VEC: copying propData's floatValues vector
 *            into outValue->value.floatValues.
 *          - For INT64/INT64_VEC: copying propData's int64Values vector
 *            into outValue->value.int64Values.
 *          - Returning INVALID_ARG if the source vector for the requested
 *            type is empty, or if data_type is unsupported.
 * @param data_type The VehiclePropertyType describing which value field to copy.
 * @param propData The decoded VehiclePropData source.
 * @param outValue Output VehiclePropValue to populate.
 * @return StatusCode::OK on success; StatusCode::INVALID_ARG on failure.
 */
StatusCode OemVehicleHvacPlatformDataParser::setVehiclePropValue(
        VehiclePropertyType    data_type,
        const VehiclePropData& propData,
        VehiclePropValue*      outValue) const
{
    /* Return INVALID_ARG immediately if the output VehiclePropValue pointer is null */
    if (outValue == nullptr)
    {
        ALOGE("Platform_HVAC [RX setVehiclePropValue] FAIL — null outValue ptr");
        return StatusCode::INVALID_ARG;
    }
    /* Log the setVehiclePropValue entry with type and property ID */
    ALOGI("Platform_HVAC [RX setVehiclePropValue] type=%d prop=0x%X",
          static_cast<int>(data_type), outValue->prop);
    /* Dispatch on property type to copy the decoded value into the correct field */
    switch (data_type)
    {
        case VehiclePropertyType::BOOLEAN:
        /* Fall through: BOOLEAN, INT32, and INT32_VEC all use the int32Values field */
        case VehiclePropertyType::INT32:
        case VehiclePropertyType::INT32_VEC:
            /* Return INVALID_ARG if the source int32 values vector is empty */
            if (propData.getInt32Values().empty())
            {
                ALOGE("Platform_HVAC [RX setVehiclePropValue] FAIL — INT32 values empty");
                return StatusCode::INVALID_ARG;
            }
            /* Resize the output int32Values vector to match the source size */
            outValue->value.int32Values.resize(propData.getInt32Values().size());
            /* Copy each element from propData into the output int32Values vector */
            for (size_t i = 0U; i < propData.getInt32Values().size(); i++)
            {
                outValue->value.int32Values[i] = propData.getInt32Values()[i];
            }
            /* Log the first element of the copied int32Values vector */
            ALOGI("Platform_HVAC [RX setVehiclePropValue] -> INT32 [0]=%d",
                  outValue->value.int32Values[0]);
            break;
        case VehiclePropertyType::FLOAT:
        /* Fall through: FLOAT and FLOAT_VEC both use the floatValues field */
        case VehiclePropertyType::FLOAT_VEC:
            /* Return INVALID_ARG if the source float values vector is empty */
            if (propData.getFloatValues().empty())
            {
                ALOGE("Platform_HVAC [RX setVehiclePropValue] FAIL — FLOAT values empty");
                return StatusCode::INVALID_ARG;
            }
            /* Resize the output floatValues vector to match the source size */
            outValue->value.floatValues.resize(propData.getFloatValues().size());
            /* Copy each element from propData into the output floatValues vector */
            for (size_t i = 0U; i < propData.getFloatValues().size(); i++)
            {
                outValue->value.floatValues[i] = propData.getFloatValues()[i];
            }
            /* Log the first element of the copied floatValues vector */
            ALOGI("Platform_HVAC [RX setVehiclePropValue] -> FLOAT [0]=%.2f",
                  outValue->value.floatValues[0]);
            break;
        case VehiclePropertyType::INT64:
        /* Fall through: INT64 and INT64_VEC both use the int64Values field */
        case VehiclePropertyType::INT64_VEC:
            /* Return INVALID_ARG if the source int64 values vector is empty */
            if (propData.getInt64Values().empty())
            {
                ALOGE("Platform_HVAC [RX setVehiclePropValue] FAIL — INT64 values empty");
                return StatusCode::INVALID_ARG;
            }
            /* Resize the output int64Values vector to match the source size */
            outValue->value.int64Values.resize(propData.getInt64Values().size());
            /* Copy each element from propData into the output int64Values vector */
            for (size_t i = 0U; i < propData.getInt64Values().size(); i++)
            {
                outValue->value.int64Values[i] = propData.getInt64Values()[i];
            }
            /* Log the first element of the copied int64Values vector */
            ALOGI("Platform_HVAC [RX setVehiclePropValue] -> INT64 [0]=%lld",
                  static_cast<long long>(outValue->value.int64Values[0]));
            break;
        default:
            /* Log an error for any unsupported property type and return INVALID_ARG */
            ALOGE("Platform_HVAC [RX setVehiclePropValue] FAIL — unsupported type=%d",
                  static_cast<int>(data_type));
            return StatusCode::INVALID_ARG;
    }
    return StatusCode::OK;
}

/* ─── RX cache ──────────────────────────────────────────────────────────────── */

/**
 * @brief Updates the RX cache with the most recently received frame.
 * @details This function is responsible for:
 *          - Locking mLock and inserting or updating the mRxCanData_map
 *            entry for frame_id with candata.
 * @param frame_id The CAN frame ID being cached.
 * @param candata The frame data to store.
 * @return StatusCode::OK always.
 */
StatusCode OemVehicleHvacPlatformDataParser::setCanframeData(
        uint32_t frame_id, const canfd_frame& candata)
{
    /* Acquire the mutex lock to protect access to the RX cache map */
    MuxGuard lock(mLock);
    /* Log the cache update with frame ID, DLC, and first two data bytes */
    ALOGI("Platform_HVAC [RX cache] setCanframeData frame=0x%X dlen=%d "
          "data[0]=0x%02X data[1]=0x%02X",
          frame_id, candata.len, candata.data[0], candata.data[1]);
    /* The frame has now been received; the cache holds real data from here on */
    (void)mRxReceived.insert(frame_id);
    /* Look up the existing cache entry for this frame ID */
    auto it = mRxCanData_map.find(frame_id);
    /* Insert or update the cache entry depending on whether one already exists */
    if (it == mRxCanData_map.end())
    {
        /* Insert a new cache entry for this frame ID */
        mRxCanData_map.emplace(frame_id, candata);
        /* Log that a new entry was created in the RX cache */
        ALOGI("Platform_HVAC [RX cache] setCanframeData frame=0x%X — new entry inserted",
              frame_id);
    }
    else
    {
        /* Update the existing cache entry with the new frame data */
        it->second = candata;
        /* Log that the existing RX cache entry was updated */
        ALOGI("Platform_HVAC [RX cache] setCanframeData frame=0x%X — entry updated",
              frame_id);
    }
    return StatusCode::OK;
}

bool OemVehicleHvacPlatformDataParser::isRxReceived(uint32_t frame_id) const
{
    MuxGuard lock(mLock);
    return mRxReceived.count(frame_id) != 0U;
}

void OemVehicleHvacPlatformDataParser::forgetRxFrame(uint32_t frame_id)
{
    MuxGuard lock(mLock);
    (void)mRxReceived.erase(frame_id);
}

vector<uint32_t> OemVehicleHvacPlatformDataParser::txFramesFor(int32_t propId) const
{
    MuxGuard lock(mLock);
    vector<pair<int32_t, uint32_t>> order;
    for (const auto& entry : mTxFrameData_map)
    {
        const uint32_t frameId = entry.second.getFrameId();
        for (const auto& sigPair : entry.second.getSignalData())
        {
            const OemVehicleHvacPlatformSignalData& sig = sigPair.second;
            if (sig.aosp_prop_id != propId)
            {
                continue;
            }
            auto it = std::find_if(order.begin(), order.end(),
                                   [frameId](const pair<int32_t, uint32_t>& o) {
                                       return o.second == frameId;
                                   });
            if (it == order.end())
            {
                order.emplace_back(sig.vec_index, frameId);
            }
            else if (sig.vec_index < it->first)
            {
                it->first = sig.vec_index;
            }
        }
    }
    std::sort(order.begin(), order.end());
    vector<uint32_t> frames;
    for (const auto& o : order)
    {
        frames.push_back(o.second);
    }
    return frames;
}

StatusCode OemVehicleHvacPlatformDataParser::encodeTxFrameFor(
        const VehiclePropValue& propValue, uint32_t frameId, bool zero,
        canfd_frame& outFrame)
{
    MuxGuard lock(mLock);
    const OemVehicleHvacPlatformFrameData* frameData = nullptr;
    for (const auto& entry : mTxFrameData_map)
    {
        if (entry.second.getFrameId() == frameId)
        {
            frameData = &entry.second;
            break;
        }
    }
    if (frameData == nullptr)
    {
        ALOGE("Platform_HVAC [TX owner] no TX frame 0x%X", frameId);
        return StatusCode::INVALID_ARG;
    }
    seedTxFrame(*frameData, frameId, outFrame);
    bool encoded = false;
    for (const auto& sigPair : frameData->getSignalData())
    {
        const OemVehicleHvacPlatformSignalData& sig = sigPair.second;
        if ((sig.aosp_prop_id != propValue.prop) ||
            !((sig.area_id == HVAC_PLT_AREA_ALL) || (sig.area_id == propValue.areaId) ||
              (propValue.areaId == 0)))
        {
            continue;
        }
        uint64_t raw = 0U;
        if (!zero)
        {
            if (sig.scale <= 0.0F)
            {
                raw = static_cast<uint64_t>(sig.offset);
            }
            else if (sig.vec_index >= 0)
            {
                const size_t element = static_cast<size_t>(sig.vec_index);
                if (element >= propValue.value.int32Values.size())
                {
                    ALOGE("Platform_HVAC [TX owner] prop=0x%X has no element %zu",
                          propValue.prop, element);
                    return StatusCode::INVALID_ARG;
                }
                raw = static_cast<uint64_t>(propValue.value.int32Values[element] + sig.offset);
            }
            else
            {
                raw = propValueToRaw(propValue, sig.scale, sig.offset);
            }
            if (sig.has_value_map)
            {
                const auto mapIt = sig.value_map.find(static_cast<int32_t>(raw));
                if (mapIt == sig.value_map.end())
                {
                    continue;
                }
                raw = static_cast<uint64_t>(mapIt->second);
            }
        }
        const StatusCode ret = encodeValueToFrame(sig, raw, outFrame);
        if (ret != StatusCode::OK)
        {
            return ret;
        }
        encoded = true;
    }
    if (!encoded)
    {
        return StatusCode::INVALID_ARG;
    }
    storeTxFrame(frameId, outFrame);
    return StatusCode::OK;
}

uint32_t OemVehicleHvacPlatformDataParser::txFrameOfSignal(int32_t signalId) const
{
    MuxGuard lock(mLock);
    const auto it = mTxFrameData_map.find(static_cast<uint32_t>(signalId));
    return (it == mTxFrameData_map.end()) ? 0U : it->second.getFrameId();
}

StatusCode OemVehicleHvacPlatformDataParser::encodeTxSignals(
        uint32_t frameId, const vector<pair<int32_t, int32_t>>& fields, canfd_frame& outFrame)
{
    MuxGuard lock(mLock);
    bool seeded = false;
    for (const auto& field : fields)
    {
        const auto it = mTxFrameData_map.find(static_cast<uint32_t>(field.first));
        if ((it == mTxFrameData_map.end()) || (it->second.getFrameId() != frameId))
        {
            ALOGE("Platform_HVAC [TX owner] signal 0x%X is not on TX frame 0x%X",
                  static_cast<unsigned>(field.first), frameId);
            return StatusCode::INVALID_ARG;
        }
        const auto sigIt = it->second.getSignalData().find(field.first);
        if (sigIt == it->second.getSignalData().end())
        {
            ALOGE("Platform_HVAC [TX owner] signal 0x%X has no field on frame 0x%X",
                  static_cast<unsigned>(field.first), frameId);
            return StatusCode::INVALID_ARG;
        }
        if (!seeded)
        {
            seedTxFrame(it->second, frameId, outFrame);
            seeded = true;
        }
        const StatusCode ret = encodeValueToFrame(
                sigIt->second, static_cast<uint64_t>(static_cast<uint32_t>(field.second)), outFrame);
        if (ret != StatusCode::OK)
        {
            return ret;
        }
    }
    if (!seeded)
    {
        return StatusCode::INVALID_ARG;
    }
    storeTxFrame(frameId, outFrame);
    return StatusCode::OK;
}

void OemVehicleHvacPlatformDataParser::seedTxFrame(
        const OemVehicleHvacPlatformFrameData& frameData, uint32_t frameId,
        canfd_frame& outFrame) const
{
    const auto cacheIt = mTxCanData_map.find(frameId);
    if (cacheIt != mTxCanData_map.end())
    {
        outFrame = cacheIt->second;
    }
    else
    {
        (void)memset(&outFrame, 0, sizeof(outFrame));
        outFrame.can_id = frameId;
        outFrame.len    = frameData.getDataLen();
    }
}

void OemVehicleHvacPlatformDataParser::storeTxFrame(uint32_t frameId, const canfd_frame& frame)
{
    auto it = mTxCanData_map.find(frameId);
    if (it != mTxCanData_map.end())
    {
        it->second = frame;
    }
    else
    {
        mTxCanData_map.emplace(frameId, frame);
    }
}

/**
 * @brief Reads the cached RX frame for a given frame ID.
 * @details This function is responsible for:
 *          - Locking mLock and looking up mRxCanData_map for frame_id.
 *          - Returning HVAC_PLT_DATA_NG if no cache entry exists.
 *          - Returning HVAC_PLT_DATA_DLC_ZERO if the cached DLC is zero.
 *          - Returning HVAC_PLT_DATA_DLC_VARIABLE_LEN if the cached DLC
 *            differs from data_dlc (still copying the cached frame to
 *            outFrame).
 *          - Returning HVAC_PLT_DATA_OK and copying the cached frame to
 *            outFrame otherwise.
 * @param frame_id The CAN frame ID to look up.
 * @param data_dlc The DLC of the newly received frame (for comparison).
 * @param outFrame Output cached frame data.
 * @return One of the HVAC_PLT_DATA_* result codes.
 */
int OemVehicleHvacPlatformDataParser::getCanframeData(
        uint32_t frame_id, uint8_t data_dlc, canfd_frame& outFrame)
{
    /* Acquire the mutex lock to protect access to the RX cache map */
    MuxGuard lock(mLock);
    /* Log the cache lookup with frame ID and the expected DLC */
    ALOGV("Platform_HVAC [RX cache] getCanframeData frame=0x%X expected_dlc=%d",
          frame_id, data_dlc);
    /* Search the RX cache for an entry matching the requested frame ID */
    const auto it = mRxCanData_map.find(frame_id);
    /* Return NG with a warning log if no cache entry exists for this frame */
    if (it == mRxCanData_map.end())
    {
        ALOGW("Platform_HVAC [RX cache] getCanframeData frame=0x%X -> MISS (NG)",
              frame_id);
        return HVAC_PLT_DATA_NG;
    }
    /* Return DLC_ZERO if the cached frame has a zero-length DLC */
    if (it->second.len == 0U)
    {
        ALOGW("Platform_HVAC [RX cache] getCanframeData frame=0x%X -> DLC_ZERO",
              frame_id);
        return HVAC_PLT_DATA_DLC_ZERO;
    }
    /* Return DLC_VARIABLE_LEN if the cached DLC differs from the expected DLC */
    if (it->second.len != data_dlc)
    {
        /* Copy the cached frame to outFrame even though the DLC differs */
        outFrame = it->second;
        /* Log the DLC mismatch with both the cached and expected values */
        ALOGW("Platform_HVAC [RX cache] getCanframeData frame=0x%X -> "
              "DLC_VARIABLE_LEN cached=%d expected=%d",
              frame_id, it->second.len, data_dlc);
        return HVAC_PLT_DATA_DLC_VARIABLE_LEN;
    }
    /* Copy the cached frame to the output parameter on a full cache hit */
    outFrame = it->second;
    /* Log the successful cache hit with the first two data bytes */
    ALOGV("Platform_HVAC [RX cache] getCanframeData frame=0x%X -> HIT "
          "data[0]=0x%02X data[1]=0x%02X",
          frame_id, outFrame.data[0], outFrame.data[1]);
    return HVAC_PLT_DATA_OK;
}

/**
 * @brief Checks whether a signal's byte range exceeds a variable-length frame's DLC.
 * @details This function is responsible for:
 *          - Comparing signalData.data_end against frame_dlc, logging a
 *            warning and returning true if the signal's byte range extends
 *            at or beyond the received DLC (meaning the signal is absent
 *            from this shorter frame and should be skipped).
 * @param signalData The signal descriptor to check.
 * @param frame_dlc The DLC of the received frame.
 * @return true if the signal is beyond the received DLC; false otherwise.
 */
bool OemVehicleHvacPlatformDataParser::CheckAnalizeEnd(
        const OemVehicleHvacPlatformSignalData& signalData,
        uint8_t frame_dlc) const
{
    /* Determine whether the signal's last byte lies at or beyond the frame DLC */
    const bool beyond = (signalData.data_end >= frame_dlc);
    /* Log a warning if the signal extends beyond the received frame's DLC */
    if (beyond)
    {
        ALOGW("Platform_HVAC [CheckAnalizeEnd] signal=0x%X data_end=%u >= dlc=%u "
              "-> out-of-bounds",
              (unsigned)signalData.signal_id, signalData.data_end, frame_dlc);
    }
    return beyond;
}

}  /* namespace hvac_platform */
}  /* namespace impl */
}  /* namespace V1_0 */
}  /* namespace vehicle_m */
}  /* namespace automotive */
}  /* namespace hardware */
}  /* namespace panasonic */
}  /* namespace vendor */
