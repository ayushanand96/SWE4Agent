/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2025
 *
 * OemVehicleHalHvacPlatformInfoDefine.h
 * Shared type definitions for the hvac_Platform module.
 * Mirrors OemVehicleHalHvacInfoDefine.h but is scoped to namespace hvac_platform.
 *
 * Config-driven revision:
 *   • Removed all HVAC_PLT_STATUS_CLIMATE*_ID / CMD_CLIMATE*_ID defines
 *     (frame IDs now come exclusively from XML).
 *   • Removed all HVAC_PLT_*_PROXY_ID defines
 *     (proxy mapping now carried by OemVehicleHvacPlatformSignalData.aosp_prop_id).
 *   • Added aosp_prop_id / area_id / scale / readonly fields to SignalData.
 *   • Added XmlAreaConfig / XmlPropertyConfig for <properties> section parsing.
 */

#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_hvacPlatform_InfoDefine_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_hvacPlatform_InfoDefine_H_

#include "OemDefaultConfig.h"
#include <string>
#include <vector>
#include <unordered_map>

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace hvac_platform {

using namespace std;

/* ─── CAN data analysis result codes ──────────────────────────────────────────── */
enum {
    /* Returned when a CAN data check fails due to an unrecognised frame */
    HVAC_PLT_DATA_NG               = 0,
    /* Returned when a CAN data check passes (new data received successfully) */
    HVAC_PLT_DATA_OK               = 1,
    /* Returned when the received CAN frame is byte-for-byte identical to the cache */
    HVAC_PLT_DATA_SAME             = 2,
    /* Returned when the received frame's DLC is zero (empty payload) */
    HVAC_PLT_DATA_DLC_ZERO         = 3,
    /* Returned when the received frame's DLC differs from the cached DLC (variable-length) */
    HVAC_PLT_DATA_DLC_VARIABLE_LEN = 4,
};

/* ─── Endianness / frame type ────────────────────────────────────────────────────── */
/* Big-endian byte order for CAN signal extraction */
enum { HVAC_PLT_ENDIAN_BIG = 0, HVAC_PLT_ENDIAN_LITTLE };
/* Standard (non-extended) CAN frame type */
enum { HVAC_PLT_STANDARD_FRAME = 0, HVAC_PLT_EXTENDED_FRAME };

/* ─── Frame direction (from XML dir= attribute) ──────────────────────────────────── */
/* Inbound direction: VIP → Android (dir='in' in XML) */
enum { HVAC_PLT_DIR_IN = 0, HVAC_PLT_DIR_OUT };

/* ─── autoReg flag ──────────────────────────────────────────────────────────────── */
/* Automatic registration disabled for this CAN frame */
enum { HVAC_PLT_AUTOREG_OFF = 0, HVAC_PLT_AUTOREG_ON };

/* ─── Misc constants ─────────────────────────────────────────────────────────────── */
/* DLC sentinel value indicating a variable-length CAN frame (not a fixed size) */
#define VARIABLE_LENGTH_DLC_HVAC_PLT   (255)
/* Maximum number of bits addressable within a single CAN-FD frame payload */
#define HVAC_PLT_DATA_MAX_BIT_NUM      (512U)
/* Maximum payload size in bytes for a CAN-FD frame */
#define HVAC_PLT_DATA_MAX_DATA_NUM     (64U)
/* Bit position of the MSB within a single byte (used for bit-string construction) */
#define HVAC_PLT_SIGNAL_TOP_POSITION   (7U)

/* ─── HVAC zone area IDs (from VehicleExtHvacZoneId) ────────────────────────────── */
/* These come from the fixed Android AOSP zone enum — not OEM-specific. */
/* Area ID covering all HVAC zones simultaneously (ALL = 117) */
#define HVAC_PLT_AREA_ALL              117
/* Area ID for the driver (left) zone (LEFT = 49) */
#define HVAC_PLT_AREA_LEFT             49
/* Area ID for the passenger (right) zone (RIGHT = 68) */
#define HVAC_PLT_AREA_RIGHT            68
/* Area ID for the front windshield defroster zone (FRONT_WINDOW = 1) */
#define HVAC_PLT_AREA_FRONT_WINDOW     1
/* Area ID for the rear windshield defroster zone (REAR_WINDOW = 2) */
#define HVAC_PLT_AREA_REAR_WINDOW      2

/**
 * @brief One runtime-selected decoding variant for a signal.
 * @details This struct is responsible for:
 *          - Holding the scale, offset and value_map that apply while the
 *            selector signal reads sel_value.
 *          - Being stored in OemVehicleHvacPlatformSignalData::variants.
 */
struct OemVehicleHvacPlatformVariant
{
    /* Selector raw value that selects this variant */
    int32_t                         sel_value = 0;
    /* Encoding resolution for this variant */
    float                           scale = 1.0F;
    /* Constant term for this variant */
    float                           offset = 0.0F;
    /* Raw-to-AOSP discrete translation table for this variant */
    unordered_map<int32_t, int32_t> value_map;
    /* True when a non-empty value_map was parsed for this variant */
    bool                            has_value_map = false;
};

/**
 * @brief Per-signal descriptor matching the fields the XML parser fills in.
 * @details This struct is responsible for:
 *          - Holding one <signal>'s byte/bit range and proxy-mapping metadata
 *            as parsed from signalconf_hvac_platform.xml.
 *          - Being the value type stored in OemVehicleHvacPlatformFrameData::signal_data.
 */
struct OemVehicleHvacPlatformSignalData
{
    /* XML signal id (proxy id or AOSP prop id) */
    int32_t signal_id;
    /* Start byte index (0-based) within the CAN frame payload */
    uint8_t data_start;
    /* End byte index (inclusive) within the CAN frame payload */
    uint8_t data_end;
    /* sbit: start bit within the byte (MSB = 7) */
    uint8_t start_bit_pos;
    /* ebit: end bit within the byte */
    uint8_t end_bit_pos;

    /* ── Config-driven fields (new) ────────────────────────────────────────────── */
    /* AOSP VehicleProperty enum value this signal maps to.
     * For non-proxy signals: == signal_id.
     * For proxy signals (passenger temp, defroster, etc.):
     *   == parent AOSP prop (e.g. HVAC_TEMPERATURE_SET).
     * 0 = unresolved (placeholder in XML) — falls back to
     *     signal_id for backward compatibility. */
    int32_t aosp_prop_id;
    /* Android area ID: 117=ALL, 49=LEFT, 68=RIGHT, 1=FRONT, 2=REAR */
    int32_t area_id;
    /* Encoding resolution:
     *   TX: raw = (float_value / scale) + offset   (scale>0)
     *   RX: float_value = (raw * scale) + offset
     *   Temperature 0.5 deg C uses scale=0.5; integer signals use scale=1.0 */
    float   scale;
    /* Constant/offset term, parsed from the optional XML offset= attribute
     * (default 0.0). Two roles, both generic (no hardcoded property checks):
     *   - Normal signals: added after scaling, same as any linear offset.
     *   - "Fixed value" signals (e.g. HVACFunc_Req command field that must
     *     always carry a constant enum regardless of the value CarService
     *     sent): set scale='0' + offset='<constant>'. propValueToRaw()
     *     treats scale<=0 as "ignore the incoming value entirely and encode
     *     offset as-is" — this lets one property write (e.g. a temperature
     *     JUMP target) drive TWO companion CAN signals: the real target
     *     value into one signal, and a fixed command/mode enum into another,
     *     purely via XML config (see ConvertVehiclePropValueToCanFrame()). */
    float   offset = 0.0F;
    /* 1 = reject set() with ACCESS_DENIED; 0 = writable */
    uint8_t readonly;

    /* ── Discrete value-translation map (new, 2026-07-10) ─────────────────────── */
    /* For enum-type signals where the OEM raw value has no linear relationship
     * to the AOSP enum (e.g. HVACMode_Sts DBC enum 0-12 vs VehicleHvacFanDirection
     * bitmask 1-7). Parsed from the XML <signal map='raw:aosp,raw:aosp,...'>
     * attribute. When has_value_map is true:
     *   RX: raw value MUST be a key in value_map, else the signal is discarded
     *       (not published to AOSP) — no fallback/pass-through of unmapped values.
     *   TX: not yet applied (see propValueToRaw / encodeValueToFrame notes). */
    /* Raw-to-AOSP discrete value translation table parsed from map= attribute */
    unordered_map<int32_t, int32_t> value_map;
    /* True when a non-empty value_map was parsed from the map= attribute */
    bool has_value_map = false;

    /* ── Key-event companion value (new) ───────────────────────────────────────── */
    /* Android keyCode for INT32_VEC "key event" signals (e.g. HW_KEY_INPUT),
     * parsed from the optional XML keycode= attribute. Default -1 = "not a
     * key-event signal" (ordinary linear/scale-offset/map decoding applies).
     * When keycode >= 0, getHvacData() builds the generic 3-element
     * [action, keycode, displayId] INT32_VEC payload directly from the
     * decoded raw bit (1=pressed/ACTION_DOWN, 0=released/ACTION_UP) and this
     * field — purely data-driven from XML, no per-button/per-signal C++
     * logic, mirroring the existing scale=0/offset=<N> "fixed value" pattern. */
    int32_t keycode = -1;

    /* ── Vector element index ─────────────────────────────────────────────────── */
    /* Which element of an INT32_VEC property this signal carries, parsed from
     * the optional XML index= attribute. Default -1 = "this signal carries the
     * whole value" (every existing signal).
     *
     * A Honda vendor vector is GLOBAL with one area and is addressed by array
     * index rather than by area: HONDA_HVAC_FAN_SPEED[0] is the front fan on
     * frame CENTER_0DF97B51 and [1] is the rear fan on CENTER_0DF98351. The
     * elements need not share a frame, so each arrives in its own RX pass;
     * writing element index and leaving the others alone is what keeps the
     * two from overwriting each other. Seed the whole vector with
     * <area values='...'/> so it has its full length before any frame lands. */
    int32_t vec_index = -1;

    /* ── Runtime variant selection ─────────────────────────────────────────────── */
    /* Frame id of the selector signal; 0 = no variants */
    uint32_t sel_frame_id      = 0U;
    /* Start byte index (0-based) of the selector within its frame */
    uint8_t  sel_data_start    = 0U;
    /* End byte index (inclusive) of the selector within its frame */
    uint8_t  sel_data_end      = 0U;
    /* sbit: start bit of the selector within the byte (MSB = 7) */
    uint8_t  sel_start_bit_pos = 0U;
    /* ebit: end bit of the selector within the byte */
    uint8_t  sel_end_bit_pos   = 0U;
    /* Variants in declaration order; first match on sel_value wins */
    vector<OemVehicleHvacPlatformVariant> variants;
};

/**
 * @brief Per-area config parsed from an XML <area> element.
 * @details This struct is responsible for:
 *          - Holding one area's id, min/max/initial values, and value list
 *            as parsed by OemVehicleHvacPlatformXMLParser::parseAreaTag().
 *          - Being appended to XmlPropertyConfig::areas by commitArea().
 */
struct XmlAreaConfig
{
    /* Area id (117, 49, 68, 1, 2, or 0 for global) */
    int32_t             area_id;
    /* Minimum allowed value (0.0 if not set in XML) */
    float               min_value;
    /* Maximum allowed value (0.0 if not set in XML) */
    float               max_value;
    /* Initial value written to PropStore at startup (int or float) */
    float               initial;
    /* True if min/max attributes were explicitly parsed from XML */
    bool                has_min_max;
    /* Comma-delimited int32 list used for INT32_VEC static properties */
    vector<int32_t>     values;
};

/**
 * @brief Per-property config parsed from an XML <property> element.
 * @details This struct is responsible for:
 *          - Holding one property's AOSP prop_id, access/changeMode strings,
 *            readonly flag, configarray, and its child <area> configs.
 *          - Being appended to the parser's mPropertyConfigs list by commitProperty().
 */
struct XmlPropertyConfig
{
    /* AOSP VehicleProperty enum value (from id= attribute) */
    int32_t             prop_id;
    /* Access mode string: "READ_WRITE" or "READ" */
    string              access;
    /* Change mode string: "ON_CHANGE", "STATIC", or "CONTINUOUS" */
    string              changeMode;
    /* 1 = write-blocked at VHAL level; 0 = writable */
    uint8_t             readonly;
    /* Parsed from configarray= attribute (e.g. unit list for TEMPERATURE_DISPLAY_UNITS) */
    vector<int32_t>     configArray;
    /* One entry per <area> child element within this <property> block */
    vector<XmlAreaConfig> areas;
};

/**
 * @brief Per-frame descriptor holding one <frame> element's metadata and signals.
 * @details This struct is responsible for:
 *          - Storing frame_id/data_len/auto_reg/data_dir/data_type plus the
 *            map of signal_id → OemVehicleHvacPlatformSignalData for that frame.
 *          - Providing get/set accessors for each field and helpers to
 *            insert/clear/read the signal_data map.
 */
struct OemVehicleHvacPlatformFrameData
{
private:
    /* CAN frame identifier (e.g. 0x5CA for an HVAC status frame) */
    uint32_t frame_id   = 0;
    /* Payload length in bytes (0-64 for CAN-FD) */
    uint8_t  data_len   = 0;
    /* autoReg flag: HVAC_PLT_AUTOREG_ON or HVAC_PLT_AUTOREG_OFF */
    uint8_t  auto_reg   = 0;
    /* Frame direction: HVAC_PLT_DIR_IN (VIP→Android) or HVAC_PLT_DIR_OUT (Android→VIP) */
    uint8_t  data_dir   = 0;
    /* Frame type: HVAC_PLT_STANDARD_FRAME or HVAC_PLT_EXTENDED_FRAME */
    uint8_t  data_type  = 0;
    /* Map of signal_id to signal descriptor for every signal within this frame */
    unordered_map<int32_t, OemVehicleHvacPlatformSignalData> signal_data;

public:
    /**
     * @brief Default-constructs an empty frame descriptor.
     * @return None (constructor).
     */
    OemVehicleHvacPlatformFrameData() = default;

    /**
     * @brief Constructs a frame descriptor with all fields supplied.
     * @param fid CAN frame ID.
     * @param len Payload length in bytes.
     * @param reg autoReg flag value.
     * @param dir HVAC_PLT_DIR_IN or HVAC_PLT_DIR_OUT.
     * @param type Frame type (standard/extended).
     * @param data Initial signal_id → signal-data map.
     * @return None (constructor).
     */
    OemVehicleHvacPlatformFrameData(uint32_t fid, uint8_t len, uint8_t reg,
                                    uint8_t dir, uint8_t type,
                                    std::unordered_map<int32_t, OemVehicleHvacPlatformSignalData> data)
        : frame_id(fid), data_len(len), auto_reg(reg),
          data_dir(dir), data_type(type), signal_data(std::move(data))
    {}

    /** @brief Returns the CAN frame ID. @return frame_id. */
    uint32_t getFrameId()  const { return frame_id; }
    /** @brief Sets the CAN frame ID. @param id New frame_id value. @return None. */
    void setFrameId(uint32_t id) { frame_id = id; }

    /** @brief Returns the payload length in bytes. @return data_len. */
    uint8_t  getDataLen()  const { return data_len; }
    /** @brief Sets the payload length in bytes. @param len New data_len value. @return None. */
    void setDataLen(uint8_t len) { data_len = len; }

    /** @brief Returns the autoReg flag. @return auto_reg. */
    uint8_t  getAutoReg()  const { return auto_reg; }
    /** @brief Sets the autoReg flag. @param reg New auto_reg value. @return None. */
    void setAutoReg(uint8_t reg) { auto_reg = reg; }

    /** @brief Returns the frame direction (HVAC_PLT_DIR_IN/_OUT). @return data_dir. */
    uint8_t  getDataDir()  const { return data_dir; }
    /** @brief Sets the frame direction. @param dir New data_dir value. @return None. */
    void setDataDir(uint8_t dir) { data_dir = dir; }

    /** @brief Returns the frame type (standard/extended). @return data_type. */
    uint8_t  getDataType() const { return data_type; }
    /** @brief Sets the frame type. @param type New data_type value. @return None. */
    void setDataType(uint8_t type) { data_type = type; }

    /**
     * @brief Returns the signal_id → signal-data map for this frame.
     * @return const reference to the signal_data map.
     */
    const std::unordered_map<int32_t, OemVehicleHvacPlatformSignalData>& getSignalData() const {
        return signal_data;
    }
    /** @brief Clears all signal entries from this frame. @return None. */
    void clearSignalData() { signal_data.clear(); }
    /**
     * @brief Inserts (or overwrites) one signal entry into this frame.
     * @details This function is responsible for:
     *          - Using operator[] to overwrite any duplicate key, since
     *            insert() would silently drop duplicates.
     * @param key The signal_id to insert/overwrite.
     * @param value The signal data to store (moved).
     * @return None.
     */
    void insertSignalData(int32_t key, OemVehicleHvacPlatformSignalData&& value)
    {
        /* Use operator[] to overwrite any duplicate key (insert() silently drops duplicates) */
        signal_data[key] = std::move(value);
    }
};

}  /* namespace hvac_platform */
}  /* namespace impl */
}  /* namespace V1_0 */
}  /* namespace vehicle_m */
}  /* namespace automotive */
}  /* namespace hardware */
}  /* namespace panasonic */
}  /* namespace vendor */

#endif /* vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_hvacPlatform_InfoDefine_H_ */
