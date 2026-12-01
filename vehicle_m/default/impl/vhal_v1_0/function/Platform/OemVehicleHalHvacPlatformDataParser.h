/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2025
 *
 * OemVehicleHalHvacPlatformDataParser.h
 *
 * Data parser for the hvac_Platform module.
 * Provides BOTH directions:
 *   TX  – ConvertVehiclePropValueToCanFrame()
 *   RX  – ConvertCanFrameToVehiclePropValue()
 *
 * Config-driven revision:
 *   • isCanFrameID() now iterates TX map checking aosp_prop_id (XML-driven).
 *     Fallback hardcoded blocks kept for DEFROSTER/SEAT signals whose AOSP prop
 *     ID is unknown (marked TODO — remove once XML aosp_prop values are filled).
 *   • ConvertVehiclePropValueToCanFrame() Step A: XML-driven proxy resolution
 *     via aosp_prop_id + area_id search. Same fallback applies.
 *   • propValueToRaw() takes float scale parameter (driven from sigDef.scale).
 *   • getHvacData() takes const OemVehicleHvacPlatformSignalData& to use
 *     aosp_prop_id, area_id, and scale without hardcoded proxy checks.
 *   • setPropValue() takes float scale and offset parameters
 *     (raw * scale + offset for RX float decode).
 *   • getRxFrameIds() returns set of known RX frame IDs (replaces hardcoded filter).
 *   • getPropertyConfigs() forwards XmlPropertyConfig list from XMLParser.
 */

#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_hvacPlatform_DataParser_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_hvacPlatform_DataParser_H_

#include <VehicleHalTypes.h>
#include <VehicleUtils.h>
#include <string>
#include <linux/can.h>
#include <mutex>
#include <unordered_set>
#include <vector>
#include <VehicleObjectPool.h>
#include "OemVehicleHalHvacPlatformXMLParser.h"
#include "OemVehicleHalHvacPlatformInfoDefine.h"

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace hvac_platform {

using namespace std;

/**
 * OemVehicleHvacPlatformDataParser
 *
 * Loaded at construction time from signalconf_hvac_platform.xml via
 * OemVehicleHvacPlatformXMLParser.  Two independent maps are maintained:
 *
 *   mRxFrameData_map  – frame_id  → OemVehicleHvacPlatformFrameData  (for decode)
 *   mTxFrameData_map  – signal_id → OemVehicleHvacPlatformFrameData  (for encode)
 *   mRxCanData_map    – frame_id  → last-received canfd_frame         (RX change detection)
 *   mTxCanData_map    – frame_id  → last-sent     canfd_frame         (TX cache)
 *   mPropertyConfigs  – XmlPropertyConfig list from <properties> section
 */
class OemVehicleHvacPlatformDataParser
{
public:
    /* ── Inner type used by the caller to carry decoded values ────────────────── */
    struct VehiclePropData
    {
    private:
        /* AOSP VehicleProperty identifier for this decoded value */
        int32_t          prop = 0;
        /* Decoded int32 value(s) for INT32 / INT32_VEC / BOOLEAN types */
        vector<int32_t>  int32Values;
        /* Decoded float value(s) for FLOAT / FLOAT_VEC types */
        vector<float>    floatValues;
        /* Decoded int64 value(s) for INT64 / INT64_VEC types */
        vector<int64_t>  int64Values;
        /* Decoded raw byte sequence for BYTES type */
        vector<uint8_t>  bytes;
        /* Decoded string value for STRING type */
        string           stringValue;

    public:
        /**
         * @brief Returns the AOSP property ID stored in this value container.
         * @return The property identifier.
         */
        int32_t getProp() const { return prop; }
        /**
         * @brief Sets the AOSP property ID for this value container.
         * @param value The property identifier to assign.
         * @return None.
         */
        void    setProp(int32_t value)  { prop = value; }

        /**
         * @brief Returns a const reference to the decoded int32 value vector.
         * @return Const reference to int32Values.
         */
        const vector<int32_t>& getInt32Values() const  { return int32Values; }
        /**
         * @brief Appends one int32 value to the int32Values vector.
         * @param value The int32 value to append.
         * @return None.
         */
        void setInt32Values(int32_t value) { int32Values.push_back(value); }

        /**
         * @brief Returns a const reference to the decoded float value vector.
         * @return Const reference to floatValues.
         */
        const vector<float>& getFloatValues() const { return floatValues; }
        /**
         * @brief Appends one float value to the floatValues vector.
         * @param value The float value to append.
         * @return None.
         */
        void setFloatValues(float value) { floatValues.push_back(value); }

        /**
         * @brief Returns a const reference to the decoded int64 value vector.
         * @return Const reference to int64Values.
         */
        const vector<int64_t>& getInt64Values() const { return int64Values; }
        /**
         * @brief Appends one int64 value to the int64Values vector.
         * @param value The int64 value to append.
         * @return None.
         */
        void setInt64Values(int64_t value) { int64Values.push_back(value); }

        /**
         * @brief Returns a const reference to the decoded bytes vector.
         * @return Const reference to bytes.
         */
        const vector<uint8_t>& getBytes() const { return bytes; }
        /**
         * @brief Appends one byte to the bytes vector.
         * @param value The byte value to append.
         * @return None.
         */
        void setBytes(uint8_t value) { bytes.push_back(value); }

        /**
         * @brief Returns a const reference to the decoded string value.
         * @return Const reference to stringValue.
         */
        const string& getStringValue() const { return stringValue; }
        /**
         * @brief Sets the string value for this value container.
         * @param value The string value to assign.
         * @return None.
         */
        void setStringValue(const string& value) { stringValue = value; }
    };

    /**
     * @brief Constructs the data parser and loads the XML signal configuration.
     * @details This function is responsible for:
     *          - Invoking xmlOpenRead() for both RX and TX directions to
     *            populate mRxFrameData_map, mTxFrameData_map, mRxFrameIds,
     *            and mPropertyConfigs from signalconf_hvac_platform.xml.
     * @return None (constructor).
     */
    OemVehicleHvacPlatformDataParser();
    /**
     * @brief Destroys the data parser instance.
     * @details This function is responsible for:
     *          - Releasing any resources owned by the parser (maps are
     *            destroyed automatically by their own destructors).
     * @return None (destructor).
     */
    ~OemVehicleHvacPlatformDataParser();

    /* ── TX path ─────────────────────────────────────────────────────────────── */
    /**
     * @brief Checks whether an AOSP property has a corresponding TX CAN signal.
     * @details This function is responsible for:
     *          - Returning true when the given AOSP property has at least one
     *            TX signal in the XML (dir='out') whose aosp_prop_id matches
     *            propId.
     *          - Falling back to the legacy hardcoded proxy-ID check for
     *            signals with unresolved aosp_prop (placeholder=0).
     * @param propId The AOSP property ID to check.
     * @return true if a TX CAN frame mapping exists; false otherwise.
     */
    bool isCanFrameID(int32_t propId) const;

    /**
     * @brief Looks up the TX CAN frame ID for a given signal/property ID.
     * @details This function is responsible for:
     *          - Searching mTxFrameData_map for propId and returning its
     *            associated frame_id.
     * @param propId The AOSP property (or signal) ID to look up.
     * @return The TX CAN frame_id, or 0 if not found.
     */
    uint32_t getCanFrameID(int32_t propId) const;

    /**
     * @brief Encodes a VehiclePropValue into a canfd_frame using the XML TX map.
     * @details This function is responsible for:
     *          - Proxy-remapping multi-area properties to their per-area
     *            signal ID.
     *          - Seeding the output frame from the TX cache (read-modify-write)
     *            so sibling signals already in the frame are preserved.
     *          - Encoding the new value's bits at the signal's configured
     *            bit position via encodeValueToFrame().
     *          - Updating the TX cache atomically (under mLock) before
     *            returning.
     * @param propValue The VehiclePropValue to encode.
     * @param outFrame Output canfd_frame populated with the encoded bits.
     * @return StatusCode::OK on success; an error code on failure.
     */
    StatusCode ConvertVehiclePropValueToCanFrame(const VehiclePropValue& propValue,
                                                 canfd_frame&            outFrame);

    /* ── RX path ─────────────────────────────────────────────────────────────── */
    /**
     * @brief Returns the set of all known RX CAN frame IDs.
     * @details This function is responsible for:
     *          - Returning mRxFrameIds, built from every dir='in' frame in
     *            the XML at construction time.
     *          Used by SetVehicleSignal() RX STEP1 to filter incoming CAN
     *          frames without hardcoding frame ID constants.
     * @return A const reference to the unordered_set of RX frame IDs.
     */
    const unordered_set<uint32_t>& getRxFrameIds() const;

    /**
     * @brief Detects which signals changed bits versus the RX cache.
     * @details This function is responsible for:
     *          - Performing per-signal bit-level comparison of candata
     *            against the cached frame for the same frame_id.
     *          - Appending the AOSP property ID of every changed signal to
     *            diff_prop_ids.
     * @param candata The newly received CAN/CAN-FD frame.
     * @param diff_prop_ids Output vector populated with changed property IDs.
     * @return An integer status/result code from the underlying comparison.
     */
    int isCandatamodified(const canfd_frame& candata,
                          vector<uint32_t>&  diff_prop_ids);

    /**
     * @brief Retrieves the signal descriptor for a (frame_id, signal_id) pair.
     * @details This function is responsible for:
     *          - Looking up mRxFrameData_map for the given frame_id/prop_id
     *            and filling data_config with the matching
     *            OemVehicleHvacPlatformSignalData (byte/bit position, scale,
     *            aosp_prop_id, area_id).
     * @param frame_id The CAN frame ID the signal belongs to.
     * @param prop_id The AOSP property ID (or signal ID) to look up.
     * @param data_config Output signal descriptor to populate.
     * @return StatusCode::OK if found; an error code otherwise.
     */
    StatusCode get_signal_data_config(uint32_t                          frame_id,
                                      uint32_t                          prop_id,
                                      OemVehicleHvacPlatformSignalData* data_config);

    /**
     * @brief Decodes a single signal from a raw CAN frame into VehiclePropData.
     * @details This function is responsible for:
     *          - Extracting the signal's bit range from candata via
     *            GetdataFromCanData().
     *          - Resolving proxy signal IDs back to AOSP property IDs and
     *            areas via getHvacData(), using signalData.aosp_prop_id,
     *            signalData.area_id, and signalData.scale instead of
     *            hardcoded proxy lookups.
     * @param signalData The signal descriptor describing bit position and scale.
     * @param candata The raw received CAN/CAN-FD frame.
     * @param outPropData Output VehiclePropData populated with the decoded value.
     * @param area_id Output array populated with the resolved area ID(s).
     * @return StatusCode::OK on success; an error code on failure.
     */
    StatusCode ConvertCanFrameToVehiclePropValue(
                    const OemVehicleHvacPlatformSignalData& signalData,
                    const canfd_frame&                      candata,
                    VehiclePropData&                        outPropData,
                    int32_t*                                area_id);

    /**
     * @brief Copies a decoded value from VehiclePropData into a VehiclePropValue.
     * @details This function is responsible for:
     *          - Selecting the correct value vector (int32/float/etc.) based
     *            on data_type and copying it into outValue.
     * @param data_type The VehiclePropertyType describing which value field to copy.
     * @param propData The decoded VehiclePropData source.
     * @param outValue Output VehiclePropValue to populate.
     * @return StatusCode::OK on success; an error code on failure.
     */
    StatusCode setVehiclePropValue(VehiclePropertyType     data_type,
                                   const VehiclePropData&  propData,
                                   VehiclePropValue*       outValue) const;

    /**
     * @brief Updates the RX cache with the most recently received frame.
     * @details This function is responsible for:
     *          - Storing candata under frame_id in mRxCanData_map, replacing
     *            any previous entry, for use by the next isCandatamodified()
     *            and checkCanData() call.
     * @param frame_id The CAN frame ID being cached.
     * @param candata The frame data to store.
     * @return StatusCode::OK on success; an error code on failure.
     */
    StatusCode setCanframeData(uint32_t frame_id, const canfd_frame& candata);
    /* True once a frame has been received; the RX cache entry the XML
       seeds for it is zero-filled and not a reception. */
    bool       isRxReceived(uint32_t frame_id) const;

    /* The TX frames a property's signals are wired on, ordered by the lowest
     * element index each carries. */
    vector<uint32_t> txFramesFor(int32_t propId) const;

    /* Encodes a property's signals on one TX frame: a signal with index=
     * takes that element of the vector, a fixed-value signal its offset, any
     * other the property value; with zero, every field is 0. The frame is
     * seeded from the TX cache and written back to it. */
    StatusCode encodeTxFrameFor(const VehiclePropValue& propValue, uint32_t frameId,
                                bool zero, canfd_frame& outFrame);

    /* The next copy of frame_id is compared with nothing, so every signal in
     * it is delivered again. */
    void forgetRxFrame(uint32_t frame_id);

    /* The TX frame that defines signalId; 0 when none does. */
    uint32_t txFrameOfSignal(int32_t signalId) const;

    /* Writes each (signal id, raw) of fields into its field of TX frame
     * frameId, raw as given: scale, offset and map do not apply. The frame
     * is seeded from the TX cache and written back to it. */
    StatusCode encodeTxSignals(uint32_t frameId, const vector<pair<int32_t, int32_t>>& fields,
                               canfd_frame& outFrame);
    /**
     * @brief Reads the cached RX frame for a given frame ID.
     * @details This function is responsible for:
     *          - Looking up mRxCanData_map for frame_id and returning the
     *            cached frame via outFrame.
     *          - Reporting HVAC_PLT_DATA_NG if no cache entry exists, or
     *            HVAC_PLT_DATA_DLC_ZERO if the cached DLC is zero.
     * @param frame_id The CAN frame ID to look up.
     * @param data_dlc The DLC of the newly received frame (for comparison).
     * @param outFrame Output cached frame data.
     * @return One of the HVAC_PLT_DATA_* result codes.
     */
    int        getCanframeData(uint32_t frame_id, uint8_t data_dlc,
                               canfd_frame& outFrame);

    /**
     * @brief Reads the TX cache for a given frame ID.
     * @details This function is responsible for:
     *          - Looking up mTxCanData_map for frame_id and returning the
     *            most recently sent frame via outFrame, used as the seed
     *            for read-modify-write encoding in
     *            ConvertVehiclePropValueToCanFrame().
     * @param frame_id The CAN frame ID to look up.
     * @param outFrame Output cached TX frame data.
     * @return An integer result code indicating whether a cache entry was found.
     */
    int getTxCanframeData(uint32_t frame_id, canfd_frame& outFrame) const;

    /**
     * @brief Checks whether a signal's byte range exceeds a variable-length frame's DLC.
     * @details This function is responsible for:
     *          - Comparing signalData's byte end position against frame_dlc
     *            to determine if the signal is absent from a shorter,
     *            variable-length frame.
     * @param signalData The signal descriptor to check.
     * @param frame_dlc The DLC of the received frame.
     * @return true if the signal is beyond the received DLC (should be skipped);
     *         false otherwise.
     */
    bool CheckAnalizeEnd(const OemVehicleHvacPlatformSignalData& signalData,
                         uint8_t frame_dlc) const;

    /* ── Property config accessor (new) ──────────────────────────────────────── */
    /**
     * @brief Returns the property configuration list parsed from the XML.
     * @details This function is responsible for:
     *          - Returning mPropertyConfigs, populated from the <properties>
     *            section of signalconf_hvac_platform.xml at construction.
     *          Used by OemVehicleHalHvacPlatform::onCreate() in place of a
     *          static DefaultConfigHvacPlatform.h.
     * @return A const reference to the vector of XmlPropertyConfig entries.
     */
    const vector<XmlPropertyConfig>& getPropertyConfigs() const;

private:
    /* Type alias for a scoped mutex lock guard */
    using MuxGuard = lock_guard<mutex>;

    /* The TX cache entry for a frame, or a zeroed frame of its length when
       none has been sent; and writing it back. Under mLock. */
    void seedTxFrame(const OemVehicleHvacPlatformFrameData& frameData, uint32_t frameId,
                     canfd_frame& outFrame) const;
    void storeTxFrame(uint32_t frameId, const canfd_frame& frame);
    /* Mutex protecting mTxCanData_map and mRxCanData_map during concurrent access */
    mutable mutex mLock;

    /* RX maps: keyed by frame_id for incoming (dir='in') frames */
    unordered_multimap<uint32_t, OemVehicleHvacPlatformFrameData> mRxFrameData_map;
    /* RX cache: last-received canfd_frame per frame_id for change detection */
    unordered_multimap<uint32_t, canfd_frame>                     mRxCanData_map;

    /* TX maps: keyed by signal_id for outgoing (dir='out') frame lookup */
    unordered_multimap<uint32_t, OemVehicleHvacPlatformFrameData> mTxFrameData_map;
    /* TX cache: last-sent canfd_frame per frame_id for read-modify-write encoding */
    unordered_multimap<uint32_t, canfd_frame>                     mTxCanData_map;

    /* RX frame ID set for O(1) frame filter (replaces hardcoded ID constants) */
    unordered_set<uint32_t> mRxFrameIds;
    /* RX frames received at least once (setCanframeData). */
    unordered_set<uint32_t> mRxReceived;

    /* Property configs from <properties> XML section */
    vector<XmlPropertyConfig> mPropertyConfigs;

    /**
     * @brief Loads either the RX or TX section of the XML signal configuration.
     * @details This function is responsible for:
     *          - Invoking OemVehicleHvacPlatformXMLParser to parse
     *            signalconf_hvac_platform.xml for the requested direction and
     *            populating the corresponding map (mRxFrameData_map /
     *            mTxFrameData_map / mRxFrameIds / mPropertyConfigs).
     * @param type Direction selector for which XML section to load.
     * @return true if parsing succeeded; false otherwise.
     */
    bool xmlOpenRead(int type);

    /* ── RX decode internals ─────────────────────────────────────────────────── */
    /**
     * @brief Retrieves all RX signal descriptors for a given frame.
     * @details This function is responsible for:
     *          - Collecting every OemVehicleHvacPlatformSignalData entry in
     *            mRxFrameData_map whose frame_id matches and whose byte range
     *            fits within len.
     * @param frame_id The CAN frame ID to look up signals for.
     * @param len The DLC of the received frame (bounds check).
     * @return A vector of matching signal descriptors.
     */
    vector<OemVehicleHvacPlatformSignalData> get_rx_signal_data_map(uint32_t frame_id,
                                                                     uint8_t  len);
    /**
     * @brief Resolves all AOSP property IDs mapped to a given CAN frame.
     * @details This function is responsible for:
     *          - Iterating the RX signal descriptors for can_id/data_dlc and
     *            appending each one's resolved AOSP property ID to prop_ids.
     * @param can_id The CAN frame ID to resolve.
     * @param data_dlc The DLC of the received frame.
     * @param prop_ids Output vector populated with resolved property IDs.
     * @return An integer result code indicating success/failure.
     */
    int getpropidfromCanid(uint32_t can_id, uint8_t data_dlc,
                           vector<uint32_t>& prop_ids);

    /**
     * @brief Computes the byte range and bit width for a signal.
     * @details This function is responsible for:
     *          - Deriving startpos/endpos (byte indices) and width (bit
     *            count) from signalData's configured bit positions, for use
     *            by GetdataFromCanData() and encodeValueToFrame().
     * @param signalData The signal descriptor to analyze.
     * @param startpos Output starting byte position.
     * @param endpos Output ending byte position.
     * @param width Output bit width of the signal.
     * @return StatusCode::OK on success; an error code otherwise.
     */
    StatusCode getDataAnalyzeInfo(const OemVehicleHvacPlatformSignalData& signalData,
                                  uint32_t* startpos, uint32_t* endpos,
                                  uint32_t* width) const;
    /**
     * @brief Computes the starting bit address of a signal within a frame.
     * @details This function is responsible for:
     *          - Translating signalData's byte/bit configuration into a
     *            single absolute starting bit position within the frame.
     * @param signalData The signal descriptor to analyze.
     * @param startpos Output absolute starting bit position.
     * @return StatusCode::OK on success; an error code otherwise.
     */
    StatusCode getcandatastartaddr(const OemVehicleHvacPlatformSignalData& signalData,
                                   uint32_t* startpos) const;
    /**
     * @brief Builds a binary bit-mask string for a signal's bit range.
     * @details This function is responsible for:
     *          - Constructing a string of '1' characters spanning the
     *            signal's bit width, used to mask/extract bits during
     *            decode and encode.
     * @param signalData The signal descriptor describing the bit range.
     * @return The constructed bit-mask string.
     */
    string     make_bit_mask(const OemVehicleHvacPlatformSignalData& signalData);

    /**
     * @brief Extracts a signal's raw bit string from a CAN frame's payload.
     * @details This function is responsible for:
     *          - Building an MSB-first binary string of all frame bytes into
     *            canPropData.
     *          - Extracting the signal's configured bit range as a binary
     *            substring into sPropValue.
     * @param signalData The signal descriptor describing the bit range.
     * @param candata The raw received CAN/CAN-FD frame.
     * @param canPropData Output full-frame binary string.
     * @param sPropValue Output extracted signal bit-range substring.
     * @return StatusCode::OK on success; an error code otherwise.
     */
    StatusCode GetdataFromCanData(const OemVehicleHvacPlatformSignalData& signalData,
                                  const canfd_frame& candata,
                                  string& canPropData,
                                  string& sPropValue);

    /**
     * @brief Converts a binary substring into a 64-bit unsigned integer.
     * @details This function is responsible for:
     *          - Parsing length bits starting at startBit from binaryString
     *            and returning the resulting numeric value.
     * @param binaryString The source binary string (MSB-first).
     * @param startBit The starting bit offset within binaryString.
     * @param length The number of bits to extract.
     * @return The extracted value as a uint64_t.
     */
    uint64_t extractBitsToInt64(const string& binaryString,
                                int startBit, int length) const;

    /**
     * @brief Converts a raw decoded bit value into a typed, scaled VehiclePropData.
     * @details This function is responsible for:
     *          - Applying the signal's scale and offset (raw * scale + offset)
     *            and storing the result into propData using the field matching
     *            data_type (int32/float/etc.).
     *          scale and offset are driven from signalData (XML-configured),
     *          which is the formula the signal-conf schema documents:
     *              RX: float = (raw * scale) + offset
     *          Before this, offset was read by propValueToRaw() on TX only, so
     *          an offset= on a dir='in' signal parsed, was stored, and was then
     *          ignored. A sensor coded "raw 0 = -30 degC" therefore published
     *          0 degC, with nothing logged.
     * @param data_type The VehiclePropertyType describing which value field to fill.
     * @param value The raw decoded bit value.
     * @param scale The scale factor to apply.
     * @param offset Added AFTER scaling. 0.0 leaves the value unchanged, which
     *        is what every signal that omits the attribute gets.
     * @param propData Output VehiclePropData to populate.
     * @return StatusCode::OK on success; an error code otherwise.
     */
    StatusCode setPropValue(VehiclePropertyType data_type, uint64_t value,
                            float scale, float offset,
                            VehiclePropData& propData) const;

    /**
     * @brief Resolves a decoded raw signal value into an AOSP property/area.
     * @details This function is responsible for:
     *          - Using signalData's aosp_prop_id, area_id, and scale (rather
     *            than hardcoded proxy checks) to translate the raw decoded
     *            prop_value string into a fully resolved VehiclePropData and
     *            area_id output.
     * @param canframe_id The CAN frame ID the signal was decoded from.
     * @param signalData The signal descriptor carrying aosp_prop_id/area_id/scale.
     * @param propData Output VehiclePropData to populate.
     * @param prop_value The raw decoded bit-range value as a string.
     * @param area_id Output array populated with the resolved area ID(s).
     * @return StatusCode::OK on success; an error code otherwise.
     */
    StatusCode getHvacData(uint32_t canframe_id,
                           const OemVehicleHvacPlatformSignalData& signalData,
                           VehiclePropData& propData,
                           const string& prop_value,
                           int32_t* area_id);

    /* ── TX encode internals ─────────────────────────────────────────────────── */
    /**
     * @brief Encodes a raw value into a CAN frame at the signal's bit position.
     * @details This function is responsible for:
     *          - Writing rawValue's bits into frame.data at the byte/bit
     *            offsets described by sigDef, without disturbing any other
     *            bits already present in frame (read-modify-write semantics
     *            rely on the caller having seeded frame from the TX cache).
     * @param sigDef The signal descriptor describing the target bit position.
     * @param rawValue The raw (already-scaled) value to encode.
     * @param frame The canfd_frame to encode the value into (modified in place).
     * @return StatusCode::OK on success; an error code otherwise.
     */
    StatusCode encodeValueToFrame(const OemVehicleHvacPlatformSignalData& sigDef,
                                  uint64_t   rawValue,
                                  canfd_frame& frame) const;

    /**
     * @brief Converts a typed VehiclePropValue into a raw scaled bit value.
     * @details This function is responsible for:
     *          - Reading the appropriate value field (int32/float/etc.) from
     *            propValue and dividing/converting it by scale to produce
     *            the raw integer value to encode onto the CAN bus.
     *          scale parameter is driven from sigDef.scale (XML-configured).
     *          offset parameter is driven from sigDef.offset (XML-configured).
     *          When scale <= 0.0F the incoming propValue is ignored entirely
     *          and offset is returned as-is — this is the generic "fixed
     *          value signal" pattern (e.g. HVACFunc_Req companion signals
     *          that must always carry a constant enum regardless of the
     *          value CarService sent). See OemVehicleHvacPlatformSignalData
     *          ::offset documentation for details.
     * @param propValue The VehiclePropValue to convert.
     * @param scale The scale factor to apply (inverse of RX scale).
     * @param offset The constant offset to apply (XML-configured, sigDef.offset).
     * @return The raw value ready for bit-level encoding.
     */
    uint64_t propValueToRaw(const VehiclePropValue& propValue, float scale, float offset) const;
};

}  /* namespace hvac_platform */
}  /* namespace impl */
}  /* namespace V1_0 */
}  /* namespace vehicle_m */
}  /* namespace automotive */
}  /* namespace hardware */
}  /* namespace panasonic */
}  /* namespace vendor */

#endif /* vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_hvacPlatform_DataParser_H_ */
