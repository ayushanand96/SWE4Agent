/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2025
 *
 * OemVehicleHalHvacPlatformXMLParser.h
 * Parses signalconf_hvac_platform.xml and builds two maps:
 *   mRxFrameData_map  – keyed by frame_id, contains dir='in'  frames (VIP→Android)
 *   mTxFrameData_map  – keyed by prop_id,  contains dir='out' frames (Android→VIP)
 *   mTxCanData_map    – keyed by frame_id, zero-initialised canfd_frame for TX cache
 *   mRxCanData_map    – keyed by frame_id, zero-initialised canfd_frame for RX cache
 *
 * Config-driven revision:
 *   • Parses new <signal> attributes: aosp_prop, area, scale, readonly
 *   • Parses optional <signal> attributes: map (discrete value translation),
 *     keycode (Android keyCode for INT32_VEC key-event signals, e.g. HW_KEY_INPUT)
 *   • Parses new <properties> section → builds mPropertyConfigs list
 *   • Provides getPropertyConfigs() accessor for HvacPlatform to replace
 *     DefaultConfigHvacPlatform.h at runtime.
 */

#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_hvacPlatform_XMLParser_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_hvacPlatform_XMLParser_H_

#include <string>
#include <fstream>
#include <vector>
#include <linux/can.h>
#include "OemVehicleHalHvacPlatformInfoDefine.h"

/* Path on the vendor partition where the XML is installed */
#define XML_HVAC_PLATFORM_SIGNAL_FILE  "/vendor/etc/hvac_platform/signalconf_hvac_platform.xml"

/* ── XML tag / attribute tokens ──────────────────────────────────────────────── */
/* Opening tag for <model name='...'> element */
#define HVAC_PLT_START_MODEL    "<model name='"
/* Opening tag for the root <signalconf> element */
#define HVAC_PLT_START_ROOT     "<signalconf>"
/* Closing tag for the root </signalconf> element */
#define HVAC_PLT_END_ROOT       "</signalconf>"
/* Opening delimiter of an XML comment block */
#define HVAC_PLT_START_COMMENT  "<!--"
/* Closing delimiter of an XML comment block */
#define HVAC_PLT_END_COMMENT    "-->"

/* Opening tag token for a <frame id='...'> element */
#define HVAC_PLT_START_FRAME    "<frame id='"
/* Closing tag for a </frame> element */
#define HVAC_PLT_END_FRAME      "</frame>"
/* Token for the dlen= attribute within a <frame> tag */
#define HVAC_PLT_START_DLEN     "dlen='"
/* Token for the autoReg= attribute within a <frame> tag */
#define HVAC_PLT_START_AUTOREG  "autoReg='"
/* Token for the dir= attribute within a <frame> tag */
#define HVAC_PLT_START_DIR      "dir='"

/* Opening tag token for a <signal id='...'> element */
#define HVAC_PLT_START_SIGNAL   "<signal id='"
/* Closing tag for a </signal> element */
#define HVAC_PLT_END_SIGNAL     "</signal>"
/* Token for the aosp_prop= attribute within a <signal> tag */
#define HVAC_PLT_START_AOSP_PROP "aosp_prop='"
/* Token for the area= attribute within a <signal> tag */
#define HVAC_PLT_START_AREA     "area='"
/* Token for the scale= attribute within a <signal> tag */
#define HVAC_PLT_START_SCALE    "scale='"
/* Token for the offset= attribute within a <signal> tag (default 0.0 if absent).
 * scale='0' + offset='<N>' means "ignore the incoming value, always encode N" —
 * used for fixed command/enum companion signals (e.g. HVACFunc_Req). */
#define HVAC_PLT_START_OFFSET   "offset='"
/* Token for the readonly= attribute within a <signal> tag */
#define HVAC_PLT_START_READONLY "readonly='"
/* Token for the map= attribute within a <signal> tag */
#define HVAC_PLT_START_MAP      "map='"
/* Token for the keycode= attribute within a <signal> tag (optional; INT32_VEC
 * key-event signals, e.g. HW_KEY_INPUT, default -1 = not a key-event signal) */
#define HVAC_PLT_START_KEYCODE  "keycode='"

/* Token for the index= attribute within a <signal> tag (optional; the element
   of an INT32_VEC property this signal carries. Absent = the whole value). */
#define HVAC_PLT_START_VECINDEX "index='"
/* Selector frame id on a <signal> that declares variants */
#define HVAC_PLT_START_SELFRAME "sel_frame='"
/* Selector start byte within its frame */
#define HVAC_PLT_START_SELSTART "sel_start='"
/* Selector end byte within its frame */
#define HVAC_PLT_START_SELEND   "sel_end='"
/* Selector start bit within the byte (MSB = 7) */
#define HVAC_PLT_START_SELSBIT  "sel_sbit='"
/* Selector end bit within the byte */
#define HVAC_PLT_START_SELEBIT  "sel_ebit='"
/* A <variant> element inside a <signal> */
#define HVAC_PLT_START_VARIANT  "<variant"
/* Selector value that selects a given <variant> */
#define HVAC_PLT_START_SEL      "sel='"

/* Opening tag token for a <field ...> element */
#define HVAC_PLT_START_FIELD    "<field"
/* Self-closing delimiter /> for a <field> element */
#define HVAC_PLT_END_FIELD      "/>"
/* Token for the start= byte-position attribute within a <field> tag */
#define HVAC_PLT_START_DATA     "start='"
/* Token for the end= byte-position attribute within a <field> tag */
#define HVAC_PLT_END_DATA       "end='"
/* Token for the sbit= start-bit attribute within a <field> tag */
#define HVAC_PLT_START_DATA_BIT "sbit='"
/* Token for the ebit= end-bit attribute within a <field> tag */
#define HVAC_PLT_END_DATA_BIT   "ebit='"

/* Opening tag for the <properties> section */
#define HVAC_PLT_START_PROPERTIES  "<properties>"
/* Closing tag for the </properties> section */
#define HVAC_PLT_END_PROPERTIES    "</properties>"
/* Opening tag token for a <property id='...'> element */
#define HVAC_PLT_START_PROPERTY    "<property id='"
/* Closing tag for a </property> element */
#define HVAC_PLT_END_PROPERTY      "</property>"
/* Token for the access= attribute within a <property> tag */
#define HVAC_PLT_START_ACCESS      "access='"
/* Token for the changeMode= attribute within a <property> tag */
#define HVAC_PLT_START_CHANGEMODE  "changeMode='"
/* Token for the configarray= attribute within a <property> tag */
#define HVAC_PLT_START_CONFIGARRAY "configarray='"
/* Opening tag token for an <area id='...'> child element */
#define HVAC_PLT_START_AREA_ELEM   "<area id='"
/* Token for the min= attribute within an <area> tag */
#define HVAC_PLT_START_MIN         "min='"
/* Token for the max= attribute within an <area> tag */
#define HVAC_PLT_START_MAX         "max='"
/* Token for the initial= attribute within an <area> tag */
#define HVAC_PLT_START_INITIAL     "initial='"
/* Token for the values= attribute within an <area> tag */
#define HVAC_PLT_START_VALUES      "values='"

enum {
    /* Selector constant identifying the signal XML parse type */
    HVAC_PLT_SIGNAL_XML = 0,
};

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
 * OemVehicleHvacPlatformXMLParser
 *
 * Reads signalconf_hvac_platform.xml and produces:
 *
 *   mRxFrameData_map – dir='in'  frames keyed by frame_id
 *   mTxFrameData_map – dir='out' frames keyed by signal_id (one entry per signal)
 *   mRxCanData_map   – RX cache seeds (frame_id → zeroed canfd_frame)
 *   mTxCanData_map   – TX cache seeds (frame_id → zeroed canfd_frame)
 *   mPropertyConfigs – parsed from <properties> block (replaces DefaultConfigHvacPlatform.h)
 */
class OemVehicleHvacPlatformXMLParser
{
public:
    /**
     * @brief Constructs the XML parser instance.
     * @details This function is responsible for:
     *          - Initialising member state (mInFrame/mInComment/mInProperties/
     *            mInProperty flags, temporary parse structs) to their default
     *            values ahead of a call to Read()/Open().
     * @return None (constructor).
     */
    OemVehicleHvacPlatformXMLParser();
    /**
     * @brief Destroys the XML parser instance.
     * @details This function is responsible for:
     *          - Ensuring the underlying file stream is closed via Close()
     *            semantics (owned resources clean up automatically).
     * @return None (destructor).
     */
    ~OemVehicleHvacPlatformXMLParser();

    /**
     * @brief Opens the XML file for the requested type.
     * @details This function is responsible for:
     *          - Opening mifs against XML_HVAC_PLATFORM_SIGNAL_FILE (or the
     *            file appropriate to type) for reading.
     * @param type Selector identifying which XML file/section to open.
     * @return true if the file was opened successfully; false otherwise.
     */
    bool Open(int type);
    /**
     * @brief Closes the currently open XML file stream.
     * @details This function is responsible for:
     *          - Closing mifs if it is currently open.
     * @return None.
     */
    void Close();
    /**
     * @brief Reads and fully parses the XML signal configuration file.
     * @details This function is responsible for:
     *          - Opening the file via Open(type), then scanning it line by
     *            line, dispatching to parseFrameTag()/parseSignalID()/
     *            parseFieldTag()/parsePropertyTag()/parseAreaTag() as the
     *            relevant tags are encountered, and committing completed
     *            frames/signals/properties/areas into the member maps.
     *          - Closing the file via Close() when parsing completes.
     * @param type Selector identifying which XML file/section to read.
     * @return true if parsing completed successfully; false otherwise.
     */
    bool Read(int type);
    /**
     * @brief Reads the CAN-specific portion of the XML configuration.
     * @details This function is responsible for:
     *          - Performing the CAN frame/signal-focused parse pass used to
     *            populate mRxFrameData_map/mTxFrameData_map.
     * @return true if parsing succeeded; false otherwise.
     */
    bool ReadCanXML();

    /* ── RX accessors ────────────────────────────────────────────────────────── */
    /**
     * @brief Returns the parsed RX (dir='in') frame configuration map.
     * @details This function is responsible for:
     *          - Returning mRxFrameData_map, keyed by frame_id.
     * @return The unordered_multimap of RX frame configurations.
     */
    unordered_multimap<uint32_t, OemVehicleHvacPlatformFrameData> getRxFrameConfig();
    /**
     * @brief Returns the zero-initialised RX CAN data cache seed map.
     * @details This function is responsible for:
     *          - Returning mRxCanData_map, keyed by frame_id.
     * @return The unordered_multimap of RX cache seed frames.
     */
    unordered_multimap<uint32_t, canfd_frame> getRxCanDataMap();

    /* ── TX accessors ────────────────────────────────────────────────────────── */
    /**
     * @brief Returns the parsed TX (dir='out') frame configuration map.
     * @details This function is responsible for:
     *          - Returning mTxFrameData_map, keyed by signal_id (one entry
     *            per signal).
     * @return The unordered_multimap of TX frame configurations.
     */
    unordered_multimap<uint32_t, OemVehicleHvacPlatformFrameData> getTxFrameConfig();
    /**
     * @brief Returns the zero-initialised TX CAN data cache seed map.
     * @details This function is responsible for:
     *          - Returning mTxCanData_map, keyed by frame_id.
     * @return The unordered_multimap of TX cache seed frames.
     */
    unordered_multimap<uint32_t, canfd_frame> getTxCanDataMap();

    /* ── Property config accessor (new) ──────────────────────────────────────── */
    /**
     * @brief Returns the list of property configs parsed from the <properties> section.
     * @details This function is responsible for:
     *          - Returning mPropertyConfigs, used by
     *            OemVehicleHalHvacPlatform::onCreate() to replace
     *            DefaultConfigHvacPlatform.h.
     * @return A const reference to the vector of XmlPropertyConfig entries.
     */
    const vector<XmlPropertyConfig>& getPropertyConfigs() const;

private:
    /* ── Parsed data maps ────────────────────────────────────────────────────── */
    /* dir='in' frames keyed by frame_id (RX path) */
    unordered_multimap<uint32_t, OemVehicleHvacPlatformFrameData> mRxFrameData_map;
    /* dir='out' frames keyed by signal_id (TX path) */
    unordered_multimap<uint32_t, OemVehicleHvacPlatformFrameData> mTxFrameData_map;
    /* Zero-initialised RX canfd_frame cache seeds keyed by frame_id */
    unordered_multimap<uint32_t, canfd_frame> mRxCanData_map;
    /* Zero-initialised TX canfd_frame cache seeds keyed by frame_id */
    unordered_multimap<uint32_t, canfd_frame> mTxCanData_map;

    /* ── Property configs from <properties> section ──────────────────────────── */
    /* List of property configurations parsed from the <properties> XML block */
    vector<XmlPropertyConfig> mPropertyConfigs;

    /* ── Temporary state during parsing ─────────────────────────────────────── */
    /* Accumulates data for the <frame> element currently being parsed */
    struct OemVehicleHvacPlatformFrameData  mCurrentFrameData;
    /* Accumulates data for the <signal> element currently being parsed */
    struct OemVehicleHvacPlatformSignalData mCurrentSignalData;
    /* Accumulates data for the <property> element currently being parsed */
    XmlPropertyConfig                       mCurrentPropertyConfig;
    /* Accumulates data for the <area> element currently being parsed */
    XmlAreaConfig                           mCurrentAreaConfig;

    /* Input file stream for reading the XML signal configuration file */
    ifstream mifs;
    /* True while the parser is positioned inside a <frame> … </frame> block */
    bool     mInFrame;
    /* True while the parser is positioned inside a <!-- … --> comment block */
    bool     mInComment;
    /* True while the parser is positioned inside a <properties> … </properties> block */
    bool     mInProperties;
    /* True while the parser is positioned inside a <property> … </property> block */
    bool     mInProperty;

    /* ── Internal parse helpers ─────────────────────────────────────────────── */
    /**
     * @brief Extracts the model name attribute from a <model name='...'> tag.
     * @param readStr The current line being parsed.
     * @return The extracted model name string.
     */
    string getModelData(const string& readStr) const;
    /**
     * @brief Parses a <frame ...> opening tag's attributes.
     * @details This function is responsible for:
     *          - Extracting id/dlen/autoReg/dir attributes into
     *            mCurrentFrameData ahead of subsequent <signal>/<field> parsing.
     * @param readStr The current line being parsed.
     * @return None.
     */
    void   parseFrameTag(const string& readStr);
    /**
     * @brief Commits the fully-parsed current frame into the RX/TX maps.
     * @details This function is responsible for:
     *          - Inserting mCurrentFrameData into mRxFrameData_map or
     *            mTxFrameData_map depending on its parsed direction.
     * @return true if the commit succeeded; false otherwise.
     */
    bool   commitFrameToMaps();
    /**
     * @brief Builds zero-initialised CAN data cache seed entries for a frame.
     * @details This function is responsible for:
     *          - Inserting a zero-filled canfd_frame of the given dlen into
     *            mRxCanData_map or mTxCanData_map (based on dir) keyed by frameId.
     * @param frameId The CAN frame ID to seed a cache entry for.
     * @param dlen The frame's data length code.
     * @param dir The parsed direction ('in' or 'out').
     * @return None.
     */
    void   buildCanDataEntries(uint32_t frameId, uint8_t dlen, uint8_t dir);
    /**
     * @brief Parses a <signal id='...'> opening tag's attributes.
     * @details This function is responsible for:
     *          - Extracting id/aosp_prop/area/scale/readonly attributes into
     *            mCurrentSignalData ahead of subsequent <field> parsing.
     * @param readStr The current line being parsed.
     * @return true if a signal tag was successfully parsed; false otherwise.
     */
    bool   parseSignalID(const string& readStr);
    /**
     * @brief Parses a <field .../> self-closing tag's bit position attributes.
     * @details This function is responsible for:
     *          - Extracting start/end/sbit/ebit attributes into
     *            mCurrentSignalData's byte/bit position fields.
     * @param readStr The current line being parsed.
     * @return None.
     */
    void   parseFieldTag(const string& readStr);
    /**
     * @brief Parses one <variant> element into the current signal.
     * @details This function is responsible for:
     *          - Reading sel=, and the optional scale=, offset= and map=.
     *          - Seeding scale and offset from the current signal when the
     *            variant omits them.
     *          - Appending the result to mCurrentSignalData.variants.
     * @param readStr The raw <variant> line from the XML file.
     */
    void   parseVariantTag(const string& readStr);
    /**
     * @brief Commits the fully-parsed current signal into mCurrentFrameData.
     * @details This function is responsible for:
     *          - Inserting mCurrentSignalData into mCurrentFrameData's signal
     *            map, keyed by signal_id.
     * @return None.
     */
    void   commitSignal();

    /* ── Properties section helpers (new) ────────────────────────────────────── */
    /**
     * @brief Parses a <property id='...'> opening tag's attributes.
     * @details This function is responsible for:
     *          - Extracting id/access/changeMode/configarray attributes into
     *            mCurrentPropertyConfig ahead of subsequent <area> parsing.
     * @param readStr The current line being parsed.
     * @return None.
     */
    void   parsePropertyTag(const string& readStr);
    /**
     * @brief Commits the fully-parsed current property into mPropertyConfigs.
     * @details This function is responsible for:
     *          - Appending mCurrentPropertyConfig (with its accumulated
     *            areas) to mPropertyConfigs.
     * @return None.
     */
    void   commitProperty();
    /**
     * @brief Parses an <area id='...'> tag's attributes.
     * @details This function is responsible for:
     *          - Extracting id/min/max/initial/values attributes into
     *            mCurrentAreaConfig.
     * @param readStr The current line being parsed.
     * @return None.
     */
    void   parseAreaTag(const string& readStr);
    /**
     * @brief Commits the fully-parsed current area into mCurrentPropertyConfig.
     * @details This function is responsible for:
     *          - Appending mCurrentAreaConfig to mCurrentPropertyConfig's
     *            area list.
     * @return None.
     */
    void   commitArea();
    /**
     * @brief Parses a comma-separated list of integers from an XML attribute value.
     * @details This function is responsible for:
     *          - Splitting str on commas and appending each parsed integer
     *            to out (used for configarray/values attribute lists).
     * @param str The comma-separated string to parse.
     * @param out Output vector populated with the parsed integers.
     * @return None.
     */
    void   parseCommaList(const string& str, vector<int32_t>& out) const;

    /**
     * @brief Parses a discrete value-translation map from a signal's map= attribute.
     * @details This function is responsible for:
     *          - Extracting the comma-separated "raw:aosp,raw:aosp,..." pairs
     *            following a map='...' attribute on a <signal> tag and
     *            populating out with each raw→aosp entry.
     * @param readStr The current line being parsed.
     * @param out Output map populated with raw→aosp value pairs.
     * @return true if at least one valid pair was parsed; false otherwise.
     */
    bool   parseValueMap(const string& readStr, unordered_map<int32_t, int32_t>& out) const;

    /* ── Generic attribute parser ────────────────────────────────────────────── */
    /**
     * @brief Extracts an integer attribute value from an XML tag line.
     * @details This function is responsible for:
     *          - Locating target within readStr starting at readPos, parsing
     *            the following quoted value as an integer into *val.
     * @param readStr The current line being parsed.
     * @param target The attribute token to search for (e.g. "id='").
     * @param readPos The position to begin searching from.
     * @param val Output pointer populated with the parsed integer.
     * @return The position immediately after the parsed value, for chained calls.
     */
    size_t getData(const string& readStr, const string& target,
                   size_t readPos, int* val) const;
    /**
     * @brief Extracts a floating-point attribute value from an XML tag line.
     * @details This function is responsible for:
     *          - Locating target within readStr starting at readPos, parsing
     *            the following quoted value as a float into *val.
     * @param readStr The current line being parsed.
     * @param target The attribute token to search for (e.g. "scale='").
     * @param readPos The position to begin searching from.
     * @param val Output pointer populated with the parsed float.
     * @return The position immediately after the parsed value, for chained calls.
     */
    size_t getFloatData(const string& readStr, const string& target,
                        size_t readPos, float* val) const;
    /**
     * @brief Extracts a string attribute value from an XML tag line.
     * @details This function is responsible for:
     *          - Locating target within readStr starting at readPos, copying
     *            the following quoted value into val.
     * @param readStr The current line being parsed.
     * @param target The attribute token to search for (e.g. "access='").
     * @param readPos The position to begin searching from.
     * @param val Output string populated with the parsed value.
     * @return The position immediately after the parsed value, for chained calls.
     */
    size_t getStringData(const string& readStr, const string& target,
                         size_t readPos, string& val) const;
};

}  /* namespace hvac_platform */
}  /* namespace impl */
}  /* namespace V1_0 */
}  /* namespace vehicle_m */
}  /* namespace automotive */
}  /* namespace hardware */
}  /* namespace panasonic */
}  /* namespace vendor */

#endif /* vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_hvacPlatform_XMLParser_H_ */
