/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2025
 *
 * OemVehicleHalHvacPlatformXMLParser.cpp
 *
 * Parses signalconf_hvac_platform.xml line by line at startup (called once
 * from OemVehicleHvacPlatformDataParser constructor).
 *
 * Config-driven revision:
 *   • Parses aosp_prop, area, scale, readonly on every <signal> tag.
 *   • Parses <properties> … </properties> block → XmlPropertyConfig list.
 *   • Adds getFloatData() and getStringData() generic helpers.
 *
 * Parsing flow (grep: Platform_HVAC [XML ...]):
 *   Read() → Open() → ReadCanXML()
 *     ├─ <properties>              → mInProperties = true
 *     │     └─ <property id='…'>  → parsePropertyTag()
 *     │           └─ <area id=''> → parseAreaTag()
 *     │     └─ </property>        → commitProperty()
 *     └─ </properties>            → mInProperties = false
 *
 *     ├─ <frame id='…' dir='in'>  → parseFrameTag()
 *     │     └─ <signal id='…'>    → parseSignalID() [incl. new attrs]
 *     │           └─ <field …/>   → parseFieldTag()
 *     │     └─ </signal>          → commitSignal()
 *     └─ </frame>                 → commitFrameToMaps()
 *           ├─ dir=in  → mRxFrameData_map[frame_id]
 *           └─ dir=out → mTxFrameData_map[signal_id] (one entry per signal)
 *
 * All log lines carry the "Platform_HVAC [XML]" prefix.
 */
/* Define the log tag used by Android logging macros */
#define LOG_TAG "OemVehicleHvacPlatformXMLParser"
/* Include Android logging support */
#include <log/log.h>
/* Include C-string utilities such as strlen and strcmp */
#include <cstring>
/* Include strtoul and strtof for numeric attribute parsing */
#include <cstdlib>
/* Include string stream utilities for comma-delimited list parsing */
#include <sstream>
/* Include the declaration of OemVehicleHvacPlatformXMLParser */
#include "OemVehicleHalHvacPlatformXMLParser.h"

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace hvac_platform {

/* ───────────────────────────────────────────────────────────────────────────── */
/**
 * @brief Constructs the XML parser instance with default parse state.
 * @details This function is responsible for:
 *          - Zero-initialising mCurrentFrameData/mCurrentSignalData/
 *            mCurrentPropertyConfig/mCurrentAreaConfig.
 *          - Setting mInFrame/mInComment/mInProperties/mInProperty to false.
 * @return None (constructor).
 */
OemVehicleHvacPlatformXMLParser::OemVehicleHvacPlatformXMLParser()
/* Initialize mCurrentFrameData to a zeroed default state */
    : mCurrentFrameData{},
/* Initialize mCurrentSignalData to a zeroed default state */
      mCurrentSignalData{},
/* Initialize mCurrentPropertyConfig to a zeroed default state */
      mCurrentPropertyConfig{},
/* Initialize mCurrentAreaConfig to a zeroed default state */
      mCurrentAreaConfig{},
/* Set mInFrame flag to false; parser is not inside a frame element */
      mInFrame(false),
/* Set mInComment flag to false; parser is not inside a multi-line comment */
      mInComment(false),
/* Set mInProperties flag to false; parser is not inside a properties block */
      mInProperties(false),
/* Set mInProperty flag to false; parser is not inside a property element */
      mInProperty(false)
{
    /* Log that the XML parser object has been successfully constructed */
    ALOGI("Platform_HVAC [XML] parser constructed");
}

/**
 * @brief Destroys the XML parser instance.
 * @details This function is responsible for:
 *          - Calling Close() to ensure the underlying file stream is closed.
 * @return None (destructor).
 */
OemVehicleHvacPlatformXMLParser::~OemVehicleHvacPlatformXMLParser()
{
    /* Close the XML file stream if it is still open */
    Close();
}

/* ─── Public API ─────────────────────────────────────────────────────────────── */

/**
 * @brief Opens the signalconf_hvac_platform.xml file for reading.
 * @details This function is responsible for:
 *          - Opening XML_HVAC_PLATFORM_SIGNAL_FILE into mifs.
 *          - Logging failure and returning false if the file cannot be opened.
 * @param type Unused frame-type parameter (kept for interface symmetry).
 * @return true if the file was opened successfully; false otherwise.
 */
bool OemVehicleHvacPlatformXMLParser::Open(int /*type*/)
{
    /* Log the file path that is about to be opened */
    ALOGI("Platform_HVAC [XML] Open: %s", XML_HVAC_PLATFORM_SIGNAL_FILE);
    /* Open the XML configuration file into the member file stream */
    mifs.open(XML_HVAC_PLATFORM_SIGNAL_FILE);
    /* Check whether the file was opened successfully */
    if (!mifs.is_open())
    {
        /* Log an error if the file could not be opened */
        ALOGE("Platform_HVAC [XML] Open FAILED — cannot open %s",
              XML_HVAC_PLATFORM_SIGNAL_FILE);
        /* Return false to indicate the open operation failed */
        return false;
    }
    /* Log that the file was opened without error */
    ALOGI("Platform_HVAC [XML] Open OK");
    /* Return true to indicate the file is open and ready for reading */
    return true;
}

/**
 * @brief Closes the XML file stream if it is open.
 * @details This function is responsible for:
 *          - Checking mifs.is_open() and closing the stream, logging the event.
 * @return None.
 */
void OemVehicleHvacPlatformXMLParser::Close()
{
    /* Check whether the file stream is currently open before attempting to close */
    if (mifs.is_open())
    {
        /* Close the XML file stream */
        mifs.close();
        /* Log that the file has been closed */
        ALOGI("Platform_HVAC [XML] file closed");
    }
}

/**
 * @brief Read() – top-level entry point to parse the XML config file.
 * @details This function is responsible for:
 *          - Calling Open() to open the file.
 *          - Calling ReadCanXML() to run the line-by-line parser state machine.
 *          - Calling Close() once parsing is complete.
 *          - Logging the resulting RX frame / TX prop / property config counts.
 * @param type Frame-type parameter forwarded to Open().
 * @return true on success; false if Open() or ReadCanXML() failed.
 */
bool OemVehicleHvacPlatformXMLParser::Read(int type)
{
    /* Log the start of the read operation along with the type parameter */
    ALOGI("Platform_HVAC [XML] Read start (type=%d)", type);
    /* Attempt to open the XML file; return false immediately on failure */
    if (!Open(type))
    {
        /* Return false because the file could not be opened */
        return false;
    }
    /* Run the line-by-line XML parser and capture the result */
    const bool ok = ReadCanXML();
    /* Close the file stream now that parsing is finished */
    Close();
    /* Check whether ReadCanXML() completed successfully */
    if (ok)
    {
        /* Log the counts of parsed entries on success */
        ALOGI("Platform_HVAC [XML] Read complete — "
              "RX frames=%zu TX prop entries=%zu property configs=%zu",
              mRxFrameData_map.size(), mTxFrameData_map.size(),
              mPropertyConfigs.size());
    }
    /* Handle the failure path from ReadCanXML() */
    else
    {
        /* Log an error indicating ReadCanXML() returned false */
        ALOGE("Platform_HVAC [XML] Read FAILED — ReadCanXML returned false");
    }
    /* Return the success or failure result of the parsing operation */
    return ok;
}

/**
 * @brief ReadCanXML() – line-by-line XML parser state machine.
 * @details This function is responsible for:
 *          - Reading the file line by line, tracking multi-line comments
 *            via mInComment.
 *          - Tracking the root <signalconf> element via inSignalConf.
 *          - Parsing the <properties> block: <property>/<area> tags via
 *            parsePropertyTag()/parseAreaTag(), committing via
 *            commitProperty()/commitArea(), tracked via mInProperties/mInProperty.
 *          - Parsing <frame> blocks: <signal>/<field> tags via
 *            parseFrameTag()/parseSignalID()/parseFieldTag(), committing via
 *            commitSignal()/commitFrameToMaps(), tracked via mInFrame.
 *          - Logging counts of RX frames/TX prop entries/property configs on completion.
 * @return true on completion of the line scan (always true in current implementation).
 */
bool OemVehicleHvacPlatformXMLParser::ReadCanXML()
{
    /* Log the start of the line-by-line XML scan */
    ALOGI("Platform_HVAC [XML] ReadCanXML: begin line scan");
    /* Declare a string to hold each line read from the file */
    string line;
    /* Track whether the parser is inside the root <signalconf> element */
    bool   inSignalConf = false;
    /* Initialize the line counter used for diagnostic log messages */
    int    lineNum      = 0;

    /* Read lines from the file one at a time until EOF */
    while (std::getline(mifs, line))
    {
        /* Increment the line counter for each line read */
        lineNum++;

        /* ── Comment handling ─────────────────────────────────────────────────── */
        /* Check whether the parser is currently outside a multi-line comment */
        if (!mInComment)
        {
            /* Search for a comment-start token on the current line */
            const size_t cstart = line.find(HVAC_PLT_START_COMMENT);
            /* Check whether a comment-start token was found */
            if (cstart != string::npos)
            {
                /* Search for a matching comment-end token on the same line */
                const size_t cend = line.find(HVAC_PLT_END_COMMENT, cstart);
                /* If there is no closing token, the comment spans multiple lines */
                if (cend == string::npos)
                {
                    /* Mark the parser as being inside a multi-line comment */
                    mInComment = true;
                    /* Log that a multi-line comment has started */
                    ALOGD("Platform_HVAC [XML] line %d: multi-line comment start", lineNum);
                }
                /* Skip to the next line; the current line is part of a comment */
                continue;
            }
        }
        /* Handle the case where the parser is currently inside a multi-line comment */
        else
        {
            /* Check whether the current line contains the comment-end token */
            if (line.find(HVAC_PLT_END_COMMENT) != string::npos)
            {
                /* Mark the parser as no longer inside a multi-line comment */
                mInComment = false;
                /* Log that the multi-line comment has ended */
                ALOGD("Platform_HVAC [XML] line %d: multi-line comment end", lineNum);
            }
            /* Skip the current line since it is inside a comment */
            continue;
        }

        /* ── Root element ───────────────────────────────────────────────────────── */
        /* Check whether the current line contains the root opening tag */
        if (line.find(HVAC_PLT_START_ROOT) != string::npos)
        {
            /* Mark the parser as being inside the root signalconf element */
            inSignalConf = true;
            /* Log that the root element has been found */
            ALOGI("Platform_HVAC [XML] line %d: <signalconf> root found", lineNum);
            /* Skip to the next line after processing the root open tag */
            continue;
        }
        /* Check whether the current line contains the root closing tag */
        if (line.find(HVAC_PLT_END_ROOT) != string::npos)
        {
            /* Mark the parser as being outside the root signalconf element */
            inSignalConf = false;
            /* Log that the root element has been closed */
            ALOGI("Platform_HVAC [XML] line %d: </signalconf> root closed", lineNum);
            /* Skip to the next line after processing the root close tag */
            continue;
        }
        /* Skip lines that appear before the root element opens or after it closes */
        if (!inSignalConf)
        {
            /* Continue to the next line since we are outside the root element */
            continue;
        }

        /* ── Properties section ─────────────────────────────────────────────────── */
        /* Check whether the current line contains the properties section open tag */
        if (line.find(HVAC_PLT_START_PROPERTIES) != string::npos)
        {
            /* Mark the parser as being inside the properties block */
            mInProperties = true;
            /* Log that the properties section has started */
            ALOGI("Platform_HVAC [XML] line %d: <properties> section start", lineNum);
            /* Skip to the next line after processing the properties open tag */
            continue;
        }
        /* Check whether the current line contains the properties section close tag */
        if (line.find(HVAC_PLT_END_PROPERTIES) != string::npos)
        {
            /* Mark the parser as being outside the properties block */
            mInProperties = false;
            /* Log that the properties section has ended along with parse counts */
            ALOGI("Platform_HVAC [XML] line %d: </properties> section end "
                  "— %zu property config(s) parsed", lineNum, mPropertyConfigs.size());
            /* Skip to the next line after processing the properties close tag */
            continue;
        }

        /* Dispatch to property-section handlers when inside the properties block */
        if (mInProperties)
        {
            /* ── <property id='…'> ──────────────────────────────────────────────── */
            /* Check whether the current line opens a new property element */
            if (line.find(HVAC_PLT_START_PROPERTY) != string::npos)
            {
                /* Reset the current property config to a clean default state */
                mCurrentPropertyConfig = XmlPropertyConfig{};
                /* Set the flag indicating we are inside a property element */
                mInProperty = true;
                /* Parse the id, access, changeMode, and other attributes from the tag */
                parsePropertyTag(line);
                /* Log the parsed property element attributes */
                ALOGI("Platform_HVAC [XML] line %d: <property> id=0x%X access=%s mode=%s",
                      lineNum, mCurrentPropertyConfig.prop_id,
                      mCurrentPropertyConfig.access.c_str(),
                      mCurrentPropertyConfig.changeMode.c_str());
                /* Skip to the next line after processing the property open tag */
                continue;
            }
            /* ── </property> ──────────────────────────────────────────────────────── */
            /* Check whether the current line closes a property element */
            if (line.find(HVAC_PLT_END_PROPERTY) != string::npos)
            {
                /* Only commit the property if we were tracking one */
                if (mInProperty)
                {
                    /* Log the property being committed along with its area count */
                    ALOGI("Platform_HVAC [XML] line %d: </property> — commit id=0x%X "
                          "areas=%zu", lineNum,
                          mCurrentPropertyConfig.prop_id,
                          mCurrentPropertyConfig.areas.size());
                    /* Commit the completed property config to the property list */
                    commitProperty();
                    /* Clear the in-property flag now that the element is closed */
                    mInProperty = false;
                }
                /* Skip to the next line after processing the property close tag */
                continue;
            }
            /* ── <area id='…' …/> ───────────────────────────────────────────────── */
            /* Check whether we are inside a property and the line contains an area tag */
            if (mInProperty && line.find(HVAC_PLT_START_AREA_ELEM) != string::npos)
            {
                /* Reset the current area config to a clean default state */
                mCurrentAreaConfig = XmlAreaConfig{};
                /* Parse the id, min, max, initial, and values attributes from the tag */
                parseAreaTag(line);
                /* Log the parsed area element attributes */
                ALOGI("Platform_HVAC [XML] line %d: <area> id=%d initial=%.1f",
                      lineNum, mCurrentAreaConfig.area_id, mCurrentAreaConfig.initial);
                /* Commit the completed area config into the current property */
                commitArea();
                /* Skip to the next line after processing the area tag */
                continue;
            }
            /* Skip other lines that appear inside the properties block */
            continue;
        }

        /* ── Frame start ────────────────────────────────────────────────────────── */
        /* Check whether the current line opens a new frame element */
        if (line.find(HVAC_PLT_START_FRAME) != string::npos)
        {
            /* Reset the current frame data to a clean default state */
            mCurrentFrameData  = OemVehicleHvacPlatformFrameData{};
            /* Reset the current signal data to a clean default state */
            mCurrentSignalData = OemVehicleHvacPlatformSignalData{};
            /* Set the flag indicating we are now inside a frame element */
            mInFrame = true;
            /* Parse the id, dlen, autoReg, and dir attributes from the frame tag */
            parseFrameTag(line);
            /* Log the parsed frame element attributes including direction */
            ALOGI("Platform_HVAC [XML] line %d: <frame> id=0x%X dlen=%d dir=%s",
                  lineNum,
                  mCurrentFrameData.getFrameId(),
                  mCurrentFrameData.getDataLen(),
                  (mCurrentFrameData.getDataDir() == HVAC_PLT_DIR_OUT) ? "out(TX)" : "in(RX)");
            /* Skip to the next line after processing the frame open tag */
            continue;
        }

        /* ── Frame end ──────────────────────────────────────────────────────────── */
        /* Check whether the current line closes a frame element */
        if (line.find(HVAC_PLT_END_FRAME) != string::npos)
        {
            /* Only commit the frame if we were tracking one */
            if (mInFrame)
            {
                /* Log the frame being committed along with its signal count */
                ALOGI("Platform_HVAC [XML] line %d: </frame> — committing frame=0x%X "
                      "with %zu signal(s)",
                      lineNum,
                      mCurrentFrameData.getFrameId(),
                      mCurrentFrameData.getSignalData().size());
                /* Commit the completed frame data into the appropriate map */
                (void)commitFrameToMaps();
                /* Clear the in-frame flag now that the element is closed */
                mInFrame = false;
            }
            /* Skip to the next line after processing the frame close tag */
            continue;
        }

        /* Skip lines that appear outside of an active frame element */
        if (!mInFrame)
        {
            /* Continue to the next line since we are not inside a frame */
            continue;
        }

        /* ── Signal start ───────────────────────────────────────────────────────── */
        /* Check whether the current line opens a new signal element */
        if (line.find(HVAC_PLT_START_SIGNAL) != string::npos)
        {
            /* Reset the current signal data to a clean default state */
            mCurrentSignalData = OemVehicleHvacPlatformSignalData{};
            /* Set the default aosp_prop_id to zero before parsing */
            mCurrentSignalData.aosp_prop_id = 0;
            /* Set the default area_id to the all-zones sentinel value */
            mCurrentSignalData.area_id      = HVAC_PLT_AREA_ALL;
            /* Set the default scale factor to 1.0 (no scaling) */
            mCurrentSignalData.scale        = 1.0F;
            /* Set the default readonly flag to zero (writable) */
            mCurrentSignalData.readonly     = 0;
            /* Parse the id, aosp_prop, area, scale, and readonly attributes */
            (void)parseSignalID(line);
            /* Log the parsed signal element attributes */
            ALOGI("Platform_HVAC [XML] line %d: <signal> id=0x%X aosp_prop=0x%X "
                  "area=%d scale=%.2f readonly=%d (frame=0x%X)",
                  lineNum,
                  (unsigned)mCurrentSignalData.signal_id,
                  (unsigned)mCurrentSignalData.aosp_prop_id,
                  mCurrentSignalData.area_id,
                  mCurrentSignalData.scale,
                  mCurrentSignalData.readonly,
                  mCurrentFrameData.getFrameId());
            /* Skip to the next line after processing the signal open tag */
            continue;
        }

        /* ── Signal end ─────────────────────────────────────────────────────────── */
        /* Check whether the current line closes a signal element */
        if (line.find(HVAC_PLT_END_SIGNAL) != string::npos)
        {
            /* Log the signal being committed along with its byte and bit ranges */
            ALOGI("Platform_HVAC [XML] line %d: </signal> — commit signal=0x%X "
                  "byte[%u..%u] bit[%u..%u] to frame=0x%X",
                  lineNum,
                  (unsigned)mCurrentSignalData.signal_id,
                  mCurrentSignalData.data_start, mCurrentSignalData.data_end,
                  mCurrentSignalData.start_bit_pos, mCurrentSignalData.end_bit_pos,
                  mCurrentFrameData.getFrameId());
            /* Commit the completed signal data into the current frame */
            commitSignal();
            /* Skip to the next line after processing the signal close tag */
            continue;
        }

        /* ── Variant tag ────────────────────────────────────────────────────────── */
        /* Check whether the current line declares a decoding variant */
        if (line.find(HVAC_PLT_START_VARIANT) != string::npos)
        {
            /* Parse sel=, and the optional scale=, offset= and map= */
            parseVariantTag(line);
            /* Skip to the next line after processing the variant tag */
            continue;
        }

        /* ── Field tag ──────────────────────────────────────────────────────────── */
        /* Check whether the current line contains a field element */
        if (line.find(HVAC_PLT_START_FIELD) != string::npos)
        {
            /* Parse the data_start, data_end, start_bit_pos, and end_bit_pos attributes */
            parseFieldTag(line);
            /* Log the parsed field element byte and bit range attributes */
            ALOGD("Platform_HVAC [XML] line %d: <field> signal=0x%X "
                  "byte[%u..%u] bit[%u..%u]",
                  lineNum,
                  (unsigned)mCurrentSignalData.signal_id,
                  mCurrentSignalData.data_start, mCurrentSignalData.data_end,
                  mCurrentSignalData.start_bit_pos, mCurrentSignalData.end_bit_pos);
            /* Skip to the next line after processing the field tag */
            continue;
        }
    }

    /* Log the final line count and resulting map sizes after the full scan */
    ALOGI("Platform_HVAC [XML] ReadCanXML complete — %d lines scanned  "
          "RX frames=%zu  TX prop entries=%zu  property configs=%zu",
          lineNum, mRxFrameData_map.size(), mTxFrameData_map.size(),
          mPropertyConfigs.size());
    /* Return true to indicate the scan completed without a fatal error */
    return true;
}

/* ─── Map accessors ──────────────────────────────────────────────────────────── */

/**
 * @brief Returns the parsed RX frame configuration map.
 * @details This function is responsible for:
 *          - Returning a copy of mRxFrameData_map (keyed by frame_id).
 * @return unordered_multimap of frame_id → OemVehicleHvacPlatformFrameData for RX frames.
 */
unordered_multimap<uint32_t, OemVehicleHvacPlatformFrameData>
OemVehicleHvacPlatformXMLParser::getRxFrameConfig()
{
    /* Log the number of RX frame entries being returned */
    ALOGI("Platform_HVAC [XML] getRxFrameConfig — returning %zu RX frame entry(s)",
          mRxFrameData_map.size());
    /* Return a copy of the RX frame configuration map */
    return mRxFrameData_map;
}

/**
 * @brief Returns the RX CAN-data cache map.
 * @details This function is responsible for:
 *          - Returning a copy of mRxCanData_map (zero-filled cache entries
 *            pre-allocated by buildCanDataEntries()).
 * @return unordered_multimap of frame_id → canfd_frame for RX cache entries.
 */
unordered_multimap<uint32_t, canfd_frame>
OemVehicleHvacPlatformXMLParser::getRxCanDataMap()
{
    /* Log the number of RX cache entries being returned */
    ALOGI("Platform_HVAC [XML] getRxCanDataMap — returning %zu RX cache entry(s)",
          mRxCanData_map.size());
    /* Return a copy of the RX CAN data cache map */
    return mRxCanData_map;
}

/**
 * @brief Returns the parsed TX frame configuration map.
 * @details This function is responsible for:
 *          - Returning a copy of mTxFrameData_map (keyed by signal_id, one
 *            entry per TX signal).
 * @return unordered_multimap of signal_id → OemVehicleHvacPlatformFrameData for TX signals.
 */
unordered_multimap<uint32_t, OemVehicleHvacPlatformFrameData>
OemVehicleHvacPlatformXMLParser::getTxFrameConfig()
{
    /* Log the number of TX prop entries being returned */
    ALOGI("Platform_HVAC [XML] getTxFrameConfig — returning %zu TX prop entry(s)",
          mTxFrameData_map.size());
    /* Return a copy of the TX frame configuration map */
    return mTxFrameData_map;
}

/**
 * @brief Returns the TX CAN-data cache map.
 * @details This function is responsible for:
 *          - Returning a copy of mTxCanData_map (zero-filled cache entries
 *            pre-allocated by buildCanDataEntries()).
 * @return unordered_multimap of frame_id → canfd_frame for TX cache entries.
 */
unordered_multimap<uint32_t, canfd_frame>
OemVehicleHvacPlatformXMLParser::getTxCanDataMap()
{
    /* Log the number of TX cache entries being returned */
    ALOGI("Platform_HVAC [XML] getTxCanDataMap — returning %zu TX cache entry(s)",
          mTxCanData_map.size());
    /* Return a copy of the TX CAN data cache map */
    return mTxCanData_map;
}

/**
 * @brief Returns the parsed property configuration list.
 * @details This function is responsible for:
 *          - Returning a const reference to mPropertyConfigs, populated by
 *            commitProperty() during ReadCanXML().
 * @return const reference to the vector of XmlPropertyConfig entries.
 */
const vector<XmlPropertyConfig>& OemVehicleHvacPlatformXMLParser::getPropertyConfigs() const
{
    /* Return a const reference to the vector of parsed property configurations */
    return mPropertyConfigs;
}

/* ─── Internal helpers ───────────────────────────────────────────────────────── */

/**
 * @brief Extracts id, dlen, autoReg, and dir attributes from a <frame> tag.
 * @details This function is responsible for:
 *          - Parsing "<frame id='…' dlen='…' autoReg='…' dir='in|out'>".
 *          - Storing results in mCurrentFrameData for later commitFrameToMaps().
 *          - dir='in'  → RX frame (VIP → Android): stored in mRxFrameData_map
 *            keyed by frame_id.
 *          - dir='out' → TX frame (Android → VIP): stored in mTxFrameData_map
 *            keyed by signal_id.
 * @param readStr The raw XML line containing the <frame> tag.
 * @return None.
 */
void OemVehicleHvacPlatformXMLParser::parseFrameTag(const string& readStr)
{
    /* Declare an integer to receive the parsed attribute value */
    int val = 0;
    /* Parse the id attribute from the <frame> tag */
    size_t pos = getData(readStr, HVAC_PLT_START_FRAME, 0U, &val);
    /* Store the parsed frame id if the attribute was found */
    if (pos != string::npos)
    {
        /* Set the frame ID in the current frame data object */
        mCurrentFrameData.setFrameId(static_cast<uint32_t>(val));
    }
    /* Parse the dlen attribute from the <frame> tag */
    pos = getData(readStr, HVAC_PLT_START_DLEN, 0U, &val);
    /* Store the parsed data length if the attribute was found */
    if (pos != string::npos)
    {
        /* Set the data length in the current frame data object */
        mCurrentFrameData.setDataLen(static_cast<uint8_t>(val));
    }
    /* Parse the autoReg attribute from the <frame> tag */
    pos = getData(readStr, HVAC_PLT_START_AUTOREG, 0U, &val);
    /* Store the parsed autoReg flag if the attribute was found */
    if (pos != string::npos)
    {
        /* Set the autoReg flag in the current frame data object */
        mCurrentFrameData.setAutoReg(static_cast<uint8_t>(val));
    }
    /* Search for the dir attribute token in the current line */
    const size_t dirPos = readStr.find(HVAC_PLT_START_DIR);
    /* Parse the dir string value if the token was found */
    if (dirPos != string::npos)
    {
        /* Calculate the position of the attribute value after the token */
        const size_t valStart = dirPos + strlen(HVAC_PLT_START_DIR);
        /* Search for the closing quote that ends the attribute value */
        const size_t valEnd   = readStr.find('\'', valStart);
        /* Extract and apply the direction string if the closing quote was found */
        if (valEnd != string::npos)
        {
            /* Extract the direction string from between the quotes */
            const string dirStr = readStr.substr(valStart, valEnd - valStart);
            /* Set the data direction to OUT if "out", otherwise IN */
            mCurrentFrameData.setDataDir(
                (dirStr == "out") ? HVAC_PLT_DIR_OUT : HVAC_PLT_DIR_IN);
        }
    }
}

/**
 * @brief Inserts the completed mCurrentFrameData into the appropriate map.
 * @details This function is responsible for:
 *          - RX (dir='in'): inserting one entry per frame, keyed by frame_id,
 *            into mRxFrameData_map.
 *          - TX (dir='out'): inserting one entry per SIGNAL, each keyed by
 *            signal_id, into mTxFrameData_map (keyed by signal_id because
 *            ConvertVehiclePropValueToCanFrame() looks up by the proxy
 *            signal's ID, not the CAN frame ID).
 *          - Calling buildCanDataEntries() to pre-allocate zero-filled cache
 *            entries so the first RX/TX access finds a valid cache slot.
 * @return true always (kept as bool for future error signaling).
 */
bool OemVehicleHvacPlatformXMLParser::commitFrameToMaps()
{
    /* Retrieve the CAN frame ID from the current frame data */
    const uint32_t frameId = mCurrentFrameData.getFrameId();
    /* Retrieve the data direction (HVAC_PLT_DIR_IN or HVAC_PLT_DIR_OUT) */
    const uint8_t  dir     = mCurrentFrameData.getDataDir();
    /* Retrieve the payload length in bytes */
    const uint8_t  dlen    = mCurrentFrameData.getDataLen();

    /* Check whether this is an RX (inbound) frame */
    if (dir == HVAC_PLT_DIR_IN)
    {
        /* Insert the completed frame data into the RX frame map keyed by frame ID */
        mRxFrameData_map.emplace(frameId, mCurrentFrameData);
        /* Pre-allocate a zero-filled cache entry for this RX frame */
        buildCanDataEntries(frameId, dlen, HVAC_PLT_DIR_IN);
        /* Log the RX frame that has been committed to the map */
        ALOGI("Platform_HVAC [XML] commitFrame RX frame=0x%X dlen=%d signals=%zu "
              "→ mRxFrameData_map",
              frameId, dlen, mCurrentFrameData.getSignalData().size());
    }
    /* Handle TX (outbound) frames: insert one entry per signal keyed by signal_id */
    else
    {
        /* TX: one entry per signal, keyed by signal_id */
        /* Iterate over each signal in the current frame to insert a TX map entry */
        for (const auto& sig : mCurrentFrameData.getSignalData())
        {
            /* Cast the signal key to a uint32_t signal ID */
            const uint32_t sigId = static_cast<uint32_t>(sig.first);
            /* Insert the frame data into the TX frame map keyed by this signal ID */
            mTxFrameData_map.emplace(sigId, mCurrentFrameData);
            /* Log the TX signal that has been committed to the map */
            ALOGI("Platform_HVAC [XML] commitFrame TX signal=0x%X aosp_prop=0x%X "
                  "area=%d → frame=0x%X → mTxFrameData_map",
                  sigId,
                  (unsigned)sig.second.aosp_prop_id,
                  sig.second.area_id,
                  frameId);
        }
        /* Pre-allocate a zero-filled cache entry for this TX frame */
        buildCanDataEntries(frameId, dlen, HVAC_PLT_DIR_OUT);
    }
    /* Return true to indicate the commit completed successfully */
    return true;
}

/**
 * @brief Pre-allocates a zero-filled canfd_frame cache entry for a frame ID.
 * @details This function is responsible for:
 *          - Building a canfd_frame with can_id/len set from frameId/dlen.
 *          - Inserting it into mRxCanData_map (dir=IN) or mTxCanData_map
 *            (dir=OUT) only if no entry already exists for that frame_id.
 * @param frameId The CAN frame ID to seed a cache entry for.
 * @param dlen The payload length in bytes for the frame.
 * @param dir HVAC_PLT_DIR_IN or HVAC_PLT_DIR_OUT.
 * @return None.
 */
void OemVehicleHvacPlatformXMLParser::buildCanDataEntries(uint32_t frameId,
                                                           uint8_t  dlen,
                                                           uint8_t  dir)
{
    /* Zero-initialize a new canfd_frame struct for this cache entry */
    canfd_frame frame = {};
    /* Set the CAN ID field of the new cache entry */
    frame.can_id = frameId;
    /* Set the payload length field of the new cache entry */
    frame.len    = dlen;

    /* Check whether this cache entry is for an RX frame */
    if (dir == HVAC_PLT_DIR_IN)
    {
        /* Only insert if no cache entry already exists for this frame ID */
        if (mRxCanData_map.find(frameId) == mRxCanData_map.end())
        {
            /* Insert the zero-filled cache entry into the RX cache map */
            mRxCanData_map.emplace(frameId, frame);
            /* Log that an RX cache entry has been initialized */
            ALOGI("Platform_HVAC [XML] buildCanDataEntries RX cache init frame=0x%X dlen=%d",
                  frameId, dlen);
        }
    }
    /* Handle the TX frame cache entry insertion */
    else
    {
        /* Only insert if no cache entry already exists for this frame ID */
        if (mTxCanData_map.find(frameId) == mTxCanData_map.end())
        {
            /* Insert the zero-filled cache entry into the TX cache map */
            mTxCanData_map.emplace(frameId, frame);
            /* Log that a TX cache entry has been initialized */
            ALOGI("Platform_HVAC [XML] buildCanDataEntries TX cache init frame=0x%X dlen=%d",
                  frameId, dlen);
        }
    }
}

/**
 * @brief Extracts id, aosp_prop, area, scale, and readonly attributes from a <signal> tag.
 * @details This function is responsible for:
 *          - Parsing "<signal id='…' aosp_prop='…' area='…' scale='…' readonly='…'>".
 *          - Storing results in mCurrentSignalData for later commitSignal().
 *          - aosp_prop: the AOSP VehicleProperty enum value this signal maps
 *            to. For direct-map signals (e.g. HVAC_AC_ON): aosp_prop ==
 *            signal id. For proxy signals (e.g. SEAT_TEMP LEFT): aosp_prop =
 *            HVAC_SEAT_TEMPERATURE. If aosp_prop attribute is absent or 0:
 *            falls back to signal_id (logs a warning).
 *          - area: Android zone ID (117=ALL, 49=LEFT, 68=RIGHT, 1=FRONT_WIN,
 *            2=REAR_WIN).
 *          - scale: encoding resolution — TX: raw = value/scale; RX: value =
 *            raw*scale.
 *          - readonly: 1 = set() returns ACCESS_DENIED for this property.
 * @param readStr The raw XML line containing the <signal> tag.
 * @return true if the signal's id attribute was found and parsed; false otherwise.
 */
bool OemVehicleHvacPlatformXMLParser::parseSignalID(const string& readStr)
{
    /* Declare an integer to receive each parsed attribute value */
    int val = 0;
    /* Search for and parse the id attribute from the <signal> tag */
    size_t pos = getData(readStr, HVAC_PLT_START_SIGNAL, 0U, &val);
    /* Return false immediately if the id attribute was not found */
    if (pos == string::npos)
    {
        /* Log a warning that the signal id attribute is missing */
        ALOGW("Platform_HVAC [XML] parseSignalID: id attribute not found");
        /* Return false to indicate that parsing the signal id failed */
        return false;
    }
    /* Store the parsed signal id in the current signal data */
    mCurrentSignalData.signal_id = val;

    /* aosp_prop */
    /* Search for and parse the aosp_prop attribute from the <signal> tag */
    pos = getData(readStr, HVAC_PLT_START_AOSP_PROP, 0U, &val);
    /* Store the parsed aosp_prop if the attribute was found */
    if (pos != string::npos)
    {
        /* Assign the parsed AOSP property ID to the current signal data */
        mCurrentSignalData.aosp_prop_id = val;
        /* If aosp_prop is 0 (unresolved placeholder), fall back to signal_id */
        if (mCurrentSignalData.aosp_prop_id == 0)
        {
            /* Fall back to signal_id when the parsed aosp_prop_id is zero */
            mCurrentSignalData.aosp_prop_id = mCurrentSignalData.signal_id;
            /* Warn that the XML contains an unresolved aosp_prop placeholder */
            ALOGW("Platform_HVAC [XML] parseSignalID: signal=0x%X has aosp_prop=0 "
                  "(placeholder) — falling back to signal_id. "
                  "Fill aosp_prop in XML with toInt(Aosp_VehicleProperty::XXX).",
                  (unsigned)mCurrentSignalData.signal_id);
        }
    }
    /* Handle the case where no aosp_prop attribute is present in the tag */
    else
    {
        /* No aosp_prop attribute — assume signal_id == AOSP prop */
        mCurrentSignalData.aosp_prop_id = mCurrentSignalData.signal_id;
    }

    /* area */
    /* Search for and parse the area attribute from the <signal> tag */
    pos = getData(readStr, HVAC_PLT_START_AREA, 0U, &val);
    /* Store the parsed area id if the attribute was found */
    if (pos != string::npos)
    {
        /* Assign the parsed area ID to the current signal data */
        mCurrentSignalData.area_id = val;
    }
    /* Use the default all-zones area value when the attribute is absent */
    else
    {
        /* Fall back to the all-zones sentinel when area is not specified */
        mCurrentSignalData.area_id = HVAC_PLT_AREA_ALL;
    }

    /* scale (float) */
    /* Declare a float to receive the parsed scale attribute value */
    float fval = 1.0F;
    /* Search for and parse the scale attribute from the <signal> tag */
    pos = getFloatData(readStr, HVAC_PLT_START_SCALE, 0U, &fval);
    /* Store the parsed scale factor if the attribute was found */
    if (pos != string::npos)
    {
        /* Assign the parsed scale factor to the current signal data */
        mCurrentSignalData.scale = fval;
    }
    /* Use a scale factor of 1.0 when the attribute is absent */
    else
    {
        /* Default to no scaling when the scale attribute is not present */
        mCurrentSignalData.scale = 1.0F;
    }

    /* offset (float) — optional, defaults to 0.0.
     * scale='0' + offset='<N>' is the generic "fixed value signal" pattern:
     * propValueToRaw() encodes offset as-is, ignoring the incoming value —
     * used e.g. by HVACFunc_Req companion signals (see header comment). */
    /* Declare a float to receive the parsed offset attribute value */
    float offsetVal = 0.0F;
    /* Search for and parse the offset attribute from the <signal> tag */
    pos = getFloatData(readStr, HVAC_PLT_START_OFFSET, 0U, &offsetVal);
    /* Store the parsed offset if the attribute was found */
    if (pos != string::npos)
    {
        /* Assign the parsed offset to the current signal data */
        mCurrentSignalData.offset = offsetVal;
    }
    /* Use an offset of 0.0 when the attribute is absent */
    else
    {
        /* Default to no offset when the offset attribute is not present */
        mCurrentSignalData.offset = 0.0F;
    }

    /* readonly */
    /* Search for and parse the readonly attribute from the <signal> tag */
    pos = getData(readStr, HVAC_PLT_START_READONLY, 0U, &val);
    /* Store the parsed readonly flag if the attribute was found */
    if (pos != string::npos)
    {
        /* Assign the parsed readonly flag to the current signal data */
        mCurrentSignalData.readonly = static_cast<uint8_t>(val);
    }
    /* Use a readonly value of 0 (writable) when the attribute is absent */
    else
    {
        /* Default to writable when the readonly attribute is not present */
        mCurrentSignalData.readonly = 0;
    }

    /* map (discrete value-translation table, new 2026-07-10) — optional. */
    /* Absent for the vast majority of signals (linear scale is enough). */
    /* Clear any previously accumulated value-map entries before reparsing */
    mCurrentSignalData.value_map.clear();
    /* Parse the optional discrete value-translation map from the signal tag */
    mCurrentSignalData.has_value_map =
        parseValueMap(readStr, mCurrentSignalData.value_map);

    /* keycode (Android keyCode for INT32_VEC key-event signals) — optional,
     * defaults to -1 ("not a key-event signal"). See header field comment on
     * OemVehicleHvacPlatformSignalData::keycode for the generic decode rule. */
    pos = getData(readStr, HVAC_PLT_START_KEYCODE, 0U, &val);
    if (pos != string::npos)
    {
        /* Assign the parsed Android keyCode to the current signal data */
        mCurrentSignalData.keycode = val;
    }
    else
    {
        /* Default to -1 (not a key-event signal) when the attribute is absent */
        mCurrentSignalData.keycode = -1;
    }

    /* index (element of an INT32_VEC this signal carries) — optional,
     * defaults to -1 ("carries the whole value"). See the header field
     * comment on OemVehicleHvacPlatformSignalData::vec_index. */
    pos = getData(readStr, HVAC_PLT_START_VECINDEX, 0U, &val);
    if (pos != string::npos)
    {
        /* Assign the parsed element index to the current signal data */
        mCurrentSignalData.vec_index = val;
    }
    else
    {
        /* Default to -1 (signal carries the whole property value) */
        mCurrentSignalData.vec_index = -1;
    }

    /* sel_frame / sel_start / sel_end / sel_sbit / sel_ebit — optional;
     * sel_frame 0 means the signal declares no variants */
    mCurrentSignalData.variants.clear();
    mCurrentSignalData.sel_frame_id = 0U;
    pos = getData(readStr, HVAC_PLT_START_SELFRAME, 0U, &val);
    if (pos != string::npos)
    {
        /* Store the selector's frame id */
        mCurrentSignalData.sel_frame_id = static_cast<uint32_t>(val);
        /* Read the selector's start byte */
        pos = getData(readStr, HVAC_PLT_START_SELSTART, 0U, &val);
        mCurrentSignalData.sel_data_start =
                (pos != string::npos) ? static_cast<uint8_t>(val) : 0U;
        /* Read the selector's end byte */
        pos = getData(readStr, HVAC_PLT_START_SELEND, 0U, &val);
        mCurrentSignalData.sel_data_end =
                (pos != string::npos) ? static_cast<uint8_t>(val) : 0U;
        /* Read the selector's start bit */
        pos = getData(readStr, HVAC_PLT_START_SELSBIT, 0U, &val);
        mCurrentSignalData.sel_start_bit_pos =
                (pos != string::npos) ? static_cast<uint8_t>(val) : 0U;
        /* Read the selector's end bit */
        pos = getData(readStr, HVAC_PLT_START_SELEBIT, 0U, &val);
        mCurrentSignalData.sel_end_bit_pos =
                (pos != string::npos) ? static_cast<uint8_t>(val) : 0U;
        /* Log the parsed selector geometry */
        ALOGI("Platform_HVAC [XML] <signal> id=0x%X selector frame=0x%X "
              "byte[%u..%u] bit[%u..%u]",
              (unsigned)mCurrentSignalData.signal_id,
              (unsigned)mCurrentSignalData.sel_frame_id,
              mCurrentSignalData.sel_data_start,
              mCurrentSignalData.sel_data_end,
              mCurrentSignalData.sel_start_bit_pos,
              mCurrentSignalData.sel_end_bit_pos);
    }

    /* Return true to indicate that the signal id was found and parsed successfully */
    return true;
}

/**
 * @brief Parses one <variant> element into the current signal.
 * @details This function is responsible for:
 *          - Reading sel=, and the optional scale=, offset= and map=.
 *          - Seeding scale and offset from the current signal when the
 *            variant omits them.
 *          - Appending the result to mCurrentSignalData.variants.
 * @param readStr The raw <variant> line from the XML file.
 */
void OemVehicleHvacPlatformXMLParser::parseVariantTag(const string& readStr)
{
    /* Declare an integer to receive parsed integer attribute values */
    int32_t val = 0;
    /* Ignore a variant that names no selector value */
    size_t pos = getData(readStr, HVAC_PLT_START_SEL, 0U, &val);
    if (pos == string::npos)
    {
        ALOGW("Platform_HVAC [XML] <variant> without sel= on signal 0x%X — ignored",
              (unsigned)mCurrentSignalData.signal_id);
        return;
    }

    /* Seed the variant from the signal's own coding */
    OemVehicleHvacPlatformVariant variant{};
    variant.sel_value = val;
    variant.scale     = mCurrentSignalData.scale;
    variant.offset    = mCurrentSignalData.offset;

    /* scale (float) — optional */
    float fval = 0.0F;
    if (getFloatData(readStr, HVAC_PLT_START_SCALE, 0U, &fval) != string::npos)
    {
        variant.scale = fval;
    }
    /* offset (float) — optional */
    if (getFloatData(readStr, HVAC_PLT_START_OFFSET, 0U, &fval) != string::npos)
    {
        variant.offset = fval;
    }
    /* map (discrete value-translation table) — optional */
    variant.has_value_map = parseValueMap(readStr, variant.value_map);

    /* Log the parsed variant */
    ALOGI("Platform_HVAC [XML] <variant> signal=0x%X sel=%d scale=%.3f "
          "offset=%.3f map=%zu",
          (unsigned)mCurrentSignalData.signal_id, variant.sel_value,
          (double)variant.scale, (double)variant.offset,
          variant.value_map.size());
    /* Append the variant in declaration order */
    mCurrentSignalData.variants.push_back(variant);
}

/**
 * @brief Parses a discrete value-translation map from a signal's map= attribute.
 * @details See header declaration for full behavior.
 */
bool OemVehicleHvacPlatformXMLParser::parseValueMap(
        const string& readStr, unordered_map<int32_t, int32_t>& out) const
{
    /* Declare a string to receive the raw map attribute value */
    string raw;
    /* Search for and extract the map attribute value from the signal tag */
    const size_t pos = getStringData(readStr, HVAC_PLT_START_MAP, 0U, raw);
    /* Return false immediately if the map attribute was absent or empty */
    if (pos == string::npos || raw.empty())
    {
        /* Return false to indicate no value map was found */
        return false;
    }

    /* Initialize the start index for iterating through the comma-delimited pairs */
    size_t start = 0U;
    /* Iterate through each colon-separated pair in the comma-delimited map string */
    while (start < raw.size())
    {
        /* Find the next comma delimiter separating key:value pairs */
        const size_t comma = raw.find(',', start);
        /* Extract the current pair substring up to the comma or end of string */
        const string pair = raw.substr(start, comma == string::npos
                                                  ? string::npos
                                                  : comma - start);
        /* Search for the colon separator within the current pair */
        const size_t colon = pair.find(':');
        /* Parse and store the raw-to-AOSP value mapping if the colon was found */
        if (colon != string::npos)
        {
            /* Parse the raw (CAN) value from the portion before the colon */
            const int32_t rawVal = static_cast<int32_t>(std::stoi(pair.substr(0, colon)));
            /* Parse the AOSP value from the portion after the colon */
            const int32_t aospVal = static_cast<int32_t>(std::stoi(pair.substr(colon + 1)));
            /* Insert the raw-to-AOSP mapping into the output map */
            out[rawVal] = aospVal;
        }
        /* Handle a malformed pair that does not contain a colon separator */
        else
        {
            /* Log a warning for the malformed pair in the map attribute */
            ALOGW("Platform_HVAC [XML] parseValueMap: malformed pair \"%s\" in map=",
                  pair.c_str());
        }
        /* Stop iteration when the last pair has been processed */
        if (comma == string::npos)
        {
            /* Break out of the loop since there are no more pairs */
            break;
        }
        /* Advance the start index past the comma to the next pair */
        start = comma + 1;
    }
    /* Return true only if at least one valid mapping was inserted */
    return !out.empty();
}

/**
 * @brief Extracts bit/byte range attributes from a <field> tag.
 * @details This function is responsible for:
 *          - Parsing data_start/data_end (byte offsets) and start_bit_pos/
 *            end_bit_pos (bit offsets) from the <field> tag.
 *          - Storing results directly in mCurrentSignalData.
 * @param readStr The raw XML line containing the <field> tag.
 * @return None.
 */
void OemVehicleHvacPlatformXMLParser::parseFieldTag(const string& readStr)
{
    /* Declare an integer to receive each parsed attribute value */
    int val = 0;
    /* Parse the data_start byte-offset attribute from the <field> tag */
    size_t pos = getData(readStr, HVAC_PLT_START_DATA, 0U, &val);
    /* Store the parsed data_start value if the attribute was found */
    if (pos != string::npos)
    {
        /* Set the starting byte offset in the current signal data */
        mCurrentSignalData.data_start = static_cast<uint8_t>(val);
    }
    /* Parse the data_end byte-offset attribute from the <field> tag */
    pos = getData(readStr, HVAC_PLT_END_DATA, 0U, &val);
    /* Store the parsed data_end value if the attribute was found */
    if (pos != string::npos)
    {
        /* Set the ending byte offset in the current signal data */
        mCurrentSignalData.data_end = static_cast<uint8_t>(val);
    }
    /* Parse the start_bit_pos attribute from the <field> tag */
    pos = getData(readStr, HVAC_PLT_START_DATA_BIT, 0U, &val);
    /* Store the parsed start_bit_pos value if the attribute was found */
    if (pos != string::npos)
    {
        /* Set the starting bit position in the current signal data */
        mCurrentSignalData.start_bit_pos = static_cast<uint8_t>(val);
    }
    /* Parse the end_bit_pos attribute from the <field> tag */
    pos = getData(readStr, HVAC_PLT_END_DATA_BIT, 0U, &val);
    /* Store the parsed end_bit_pos value if the attribute was found */
    if (pos != string::npos)
    {
        /* Set the ending bit position in the current signal data */
        mCurrentSignalData.end_bit_pos = static_cast<uint8_t>(val);
    }
}

/**
 * @brief Commits the completed mCurrentSignalData into the current frame.
 * @details This function is responsible for:
 *          - Inserting mCurrentSignalData into mCurrentFrameData's signal map,
 *            keyed by signal_id.
 *          - Logging the committed signal's id/aosp_prop/area/scale/readonly
 *            and the frame it was committed to.
 * @return None.
 */
void OemVehicleHvacPlatformXMLParser::commitSignal()
{
    /* Insert the current signal data into the current frame's signal map */
    mCurrentFrameData.insertSignalData(mCurrentSignalData.signal_id,
                                       OemVehicleHvacPlatformSignalData(mCurrentSignalData));
    /* Log the signal that has been committed along with frame and field metadata */
    ALOGD("Platform_HVAC [XML] commitSignal signal=0x%X aosp_prop=0x%X area=%d "
          "scale=%.2f readonly=%d keycode=%d into frame=0x%X (%zu signal(s) so far)",
          (unsigned)mCurrentSignalData.signal_id,
          (unsigned)mCurrentSignalData.aosp_prop_id,
          mCurrentSignalData.area_id,
          mCurrentSignalData.scale,
          mCurrentSignalData.readonly,
          mCurrentSignalData.keycode,
          mCurrentFrameData.getFrameId(),
          mCurrentFrameData.getSignalData().size());
}

/* ─── Properties section helpers ────────────────────────────────────────────── */

/**
 * @brief Extracts id, access, changeMode, readonly, and configarray attributes from a <property> tag.
 * @details This function is responsible for:
 *          - Parsing "<property id='…' access='…' changeMode='…' …>".
 *          - Storing results in mCurrentPropertyConfig for later commitProperty().
 *          - id: AOSP VehicleProperty enum value (hex, e.g. 0x15600503 =
 *            HVAC_TEMPERATURE_SET).
 *          - access: "READ_WRITE" | "READ" — default READ_WRITE if absent.
 *          - changeMode: "ON_CHANGE" | "STATIC" | "CONTINUOUS" — default
 *            ON_CHANGE if absent.
 *          - readonly: 1 = VHAL-level write-block (ACCESS_DENIED); 0 = writable.
 *          - configarray: comma-delimited int32 list (e.g. "49,50" =
 *            Fahrenheit,Celsius unit IDs), parsed via parseCommaList().
 * @param readStr The raw XML line containing the <property> tag.
 * @return None.
 */
void OemVehicleHvacPlatformXMLParser::parsePropertyTag(const string& readStr)
{
    /* Declare an integer to receive each parsed attribute value */
    int val = 0;
    /* id */
    /* Parse the id attribute from the <property> tag */
    size_t pos = getData(readStr, HVAC_PLT_START_PROPERTY, 0U, &val);
    /* Store the parsed property id if the attribute was found */
    if (pos != string::npos)
    {
        /* Assign the parsed property ID to the current property config */
        mCurrentPropertyConfig.prop_id = val;
    }
    /* access */
    /* Declare a string to receive the parsed access attribute value */
    string sval;
    /* Parse the access attribute from the <property> tag */
    pos = getStringData(readStr, HVAC_PLT_START_ACCESS, 0U, sval);
    /* Store the parsed access string if the attribute was found */
    if (pos != string::npos)
    {
        /* Assign the parsed access string to the current property config */
        mCurrentPropertyConfig.access = sval;
    }
    /* Use a default access value of READ_WRITE when the attribute is absent */
    else
    {
        /* Default access to READ_WRITE when not specified in the XML */
        mCurrentPropertyConfig.access = "READ_WRITE";
    }
    /* changeMode */
    /* Parse the changeMode attribute from the <property> tag */
    pos = getStringData(readStr, HVAC_PLT_START_CHANGEMODE, 0U, sval);
    /* Store the parsed changeMode string if the attribute was found */
    if (pos != string::npos)
    {
        /* Assign the parsed changeMode string to the current property config */
        mCurrentPropertyConfig.changeMode = sval;
    }
    /* Use a default changeMode value of ON_CHANGE when the attribute is absent */
    else
    {
        /* Default changeMode to ON_CHANGE when not specified in the XML */
        mCurrentPropertyConfig.changeMode = "ON_CHANGE";
    }
    /* readonly */
    /* Parse the readonly attribute from the <property> tag */
    pos = getData(readStr, HVAC_PLT_START_READONLY, 0U, &val);
    /* Store the parsed readonly flag if the attribute was found */
    if (pos != string::npos)
    {
        /* Assign the parsed readonly flag to the current property config */
        mCurrentPropertyConfig.readonly = static_cast<uint8_t>(val);
    }
    /* Use a readonly value of 0 (writable) when the attribute is absent */
    else
    {
        /* Default readonly to 0 (writable) when not specified in the XML */
        mCurrentPropertyConfig.readonly = 0;
    }
    /* configarray (comma-delimited int32 list, e.g. "49,50" for Fahrenheit/Celsius) */
    /* Parse the configarray attribute from the <property> tag */
    pos = getStringData(readStr, HVAC_PLT_START_CONFIGARRAY, 0U, sval);
    /* Parse and store the configarray int list if the attribute was found */
    if (pos != string::npos)
    {
        /* Split the comma-delimited string and populate the configArray vector */
        parseCommaList(sval, mCurrentPropertyConfig.configArray);
    }
}

/**
 * @brief Commits the completed mCurrentPropertyConfig into mPropertyConfigs.
 * @details This function is responsible for:
 *          - Skipping placeholder properties with prop_id==0 (unresolved
 *            AOSP prop IDs), logging a warning.
 *          - Pushing mCurrentPropertyConfig onto mPropertyConfigs otherwise,
 *            logging its id/access/mode/areas/configarray counts.
 * @return None.
 */
void OemVehicleHvacPlatformXMLParser::commitProperty()
{
    /* Skip placeholder properties with id=0 (unresolved AOSP prop IDs) */
    /* Check whether the property has an unresolved placeholder ID of zero */
    if (mCurrentPropertyConfig.prop_id == 0)
    {
        /* Log a warning that a placeholder property is being skipped */
        ALOGW("Platform_HVAC [XML] commitProperty: skipping property with id=0 "
              "(placeholder — fill with actual AOSP prop ID in XML)");
        /* Return without committing the placeholder property */
        return;
    }
    /* Append the completed property configuration to the property configs list */
    mPropertyConfigs.push_back(mCurrentPropertyConfig);
    /* Log the committed property configuration including counts */
    ALOGI("Platform_HVAC [XML] commitProperty: id=0x%X access=%s mode=%s "
          "areas=%zu configarray=%zu",
          mCurrentPropertyConfig.prop_id,
          mCurrentPropertyConfig.access.c_str(),
          mCurrentPropertyConfig.changeMode.c_str(),
          mCurrentPropertyConfig.areas.size(),
          mCurrentPropertyConfig.configArray.size());
}

/**
 * @brief Reads id, min, max, initial, and values attributes from an <area> tag.
 * @details This function is responsible for:
 *          - Parsing area_id (int), min_value/max_value (floats, also setting
 *            has_min_max), initial (float), and values (comma-delimited
 *            int32 list via parseCommaList()).
 *          - Storing results in mCurrentAreaConfig for later commitArea().
 * @param readStr The raw XML line containing the <area> tag.
 * @return None.
 */
void OemVehicleHvacPlatformXMLParser::parseAreaTag(const string& readStr)
{
    /* Declare an integer to receive each parsed attribute value */
    int val = 0;
    /* area id */
    /* Parse the id attribute from the <area> tag */
    size_t pos = getData(readStr, HVAC_PLT_START_AREA_ELEM, 0U, &val);
    /* Store the parsed area id if the attribute was found */
    if (pos != string::npos)
    {
        /* Assign the parsed area ID to the current area config */
        mCurrentAreaConfig.area_id = val;
    }
    /* min (float) */
    /* Declare a float to receive the parsed min attribute value */
    float fval = 0.0F;
    /* Parse the min attribute from the <area> tag */
    pos = getFloatData(readStr, HVAC_PLT_START_MIN, 0U, &fval);
    /* Store the parsed minimum value if the attribute was found */
    if (pos != string::npos)
    {
        /* Assign the parsed minimum value to the current area config */
        mCurrentAreaConfig.min_value  = fval;
        /* Mark that a min/max range has been specified for this area */
        mCurrentAreaConfig.has_min_max = true;
    }
    /* max (float) */
    /* Reset the float variable before parsing the max attribute */
    fval = 0.0F;
    /* Parse the max attribute from the <area> tag */
    pos = getFloatData(readStr, HVAC_PLT_START_MAX, 0U, &fval);
    /* Store the parsed maximum value if the attribute was found */
    if (pos != string::npos)
    {
        /* Assign the parsed maximum value to the current area config */
        mCurrentAreaConfig.max_value   = fval;
        /* Mark that a min/max range has been specified for this area */
        mCurrentAreaConfig.has_min_max = true;
    }
    /* initial (float) */
    /* Reset the float variable before parsing the initial attribute */
    fval = 0.0F;
    /* Parse the initial attribute from the <area> tag */
    pos = getFloatData(readStr, HVAC_PLT_START_INITIAL, 0U, &fval);
    /* Store the parsed initial value if the attribute was found */
    if (pos != string::npos)
    {
        /* Assign the parsed initial value to the current area config */
        mCurrentAreaConfig.initial = fval;
    }
    /* values (comma-delimited int32 list) */
    /* Declare a string to receive the raw values attribute */
    string sval;
    /* Parse the values attribute from the <area> tag */
    pos = getStringData(readStr, HVAC_PLT_START_VALUES, 0U, sval);
    /* Parse and store the values int list if the attribute was found */
    if (pos != string::npos)
    {
        /* Split the comma-delimited string and populate the values vector */
        parseCommaList(sval, mCurrentAreaConfig.values);
    }
}

/**
 * @brief Commits the completed mCurrentAreaConfig into the current property's area list.
 * @details This function is responsible for:
 *          - Pushing mCurrentAreaConfig onto mCurrentPropertyConfig.areas.
 * @return None.
 */
void OemVehicleHvacPlatformXMLParser::commitArea()
{
    /* Append the completed area configuration to the current property's area list */
    mCurrentPropertyConfig.areas.push_back(mCurrentAreaConfig);
}

/**
 * @brief Parses a comma-delimited integer list attribute value.
 * @details This function is responsible for:
 *          - Splitting str on ',' and converting each token to int32_t via
 *            strtol(), appending valid tokens to out.
 *          - Example: "1,3,4,6,8" → {1,3,4,6,8}.
 * @param str The comma-delimited string to parse.
 * @param out The vector to append parsed int32_t values to.
 * @return None.
 */
void OemVehicleHvacPlatformXMLParser::parseCommaList(const string& str,
                                                       vector<int32_t>& out) const
{
    /* Return immediately if the input string is empty */
    if (str.empty()) return;
    /* Wrap the input string in an istringstream for token extraction */
    std::istringstream ss(str);
    /* Declare a string to hold each comma-separated token */
    string token;
    /* Extract each comma-separated token from the string stream */
    while (std::getline(ss, token, ','))
    {
        /* Skip empty tokens that result from consecutive commas */
        if (token.empty()) continue;
        /* Obtain a C-string pointer to the start of the token */
        const char* start = token.c_str();
        /* Declare a pointer that strtol will advance past parsed digits */
        char* end = nullptr;
        /* Convert the token string to a long integer using auto-detected base */
        const long parsed = strtol(start, &end, 0);
        /* Only append the value if at least one digit was successfully parsed */
        if (end != start)
        {
            /* Append the parsed integer value to the output vector */
            out.push_back(static_cast<int32_t>(parsed));
        }
    }
}

/* ─── Generic attribute parsers ──────────────────────────────────────────────── */

/**
 * @brief Parses a single-quoted integer (hex or decimal) attribute value.
 * @details This function is responsible for:
 *          - Locating target within readStr starting at readPos.
 *          - Extracting the substring between the following quote pair and
 *            converting it via strtoul(), writing the result to *val.
 *          - Logging a warning and returning string::npos on any parse failure.
 * @param readStr The raw XML line to search.
 * @param target The attribute name/prefix to search for (e.g. "id='").
 * @param readPos The offset within readStr to begin the search from.
 * @param val Output parameter receiving the parsed integer value.
 * @return Position after the closing quote on success; string::npos on failure.
 */
size_t OemVehicleHvacPlatformXMLParser::getData(const string& readStr,
                                                  const string& target,
                                                  size_t         readPos,
                                                  int*           val) const
{
    /* Search for the target token in the XML line starting at readPos */
    const size_t pos = readStr.find(target, readPos);
    /* Return npos if the attribute token was not found in this line */
    if (pos == string::npos)
    {
        /* Return npos to indicate that the target attribute was absent */
        return string::npos;
    }
    /* Calculate the position of the attribute value after the token */
    const size_t valStart = pos + target.size();
    /* Search for the closing single-quote that terminates the attribute value */
    const size_t valEnd   = readStr.find('\'', valStart);
    /* Return npos and log a warning if the closing quote was not found */
    if (valEnd == string::npos)
    {
        /* Log a warning that the closing quote is missing for this attribute */
        ALOGW("Platform_HVAC [XML] getData: closing quote not found for \"%s\"",
              target.c_str());
        /* Return npos to indicate a malformed attribute value */
        return string::npos;
    }
    /* Extract the attribute value substring from between the quotes */
    const string valStr = readStr.substr(valStart, valEnd - valStart);
    /* Obtain a C-string pointer to the start of the value string */
    const char* start = valStr.c_str();
    /* Declare a pointer that strtoul will advance past parsed digits */
    char*       end   = nullptr;
    /* Convert the value string to an unsigned long using auto-detected base */
    const unsigned long parsed = strtoul(start, &end, 0);
    /* Return npos and log a warning if no digits were successfully parsed */
    if (end == start)
    {
        /* Log a warning that the attribute value could not be parsed as a number */
        ALOGW("Platform_HVAC [XML] getData: parse error for \"%s\" value=\"%s\"",
              target.c_str(), valStr.c_str());
        /* Return npos to indicate a numeric parse failure */
        return string::npos;
    }
    /* Write the parsed integer value through the output pointer */
    *val = static_cast<int>(parsed);
    /* Return the position immediately after the closing quote */
    return valEnd + 1U;
}

/**
 * @brief Parses a single-quoted float attribute value.
 * @details This function is responsible for:
 *          - Locating target within readStr starting at readPos.
 *          - Extracting the substring between the following quote pair and
 *            converting it via strtof(), writing the result to *val.
 *          - Logging a warning and returning string::npos on any parse failure.
 * @param readStr The raw XML line to search.
 * @param target The attribute name/prefix to search for (e.g. "scale='").
 * @param readPos The offset within readStr to begin the search from.
 * @param val Output parameter receiving the parsed float value.
 * @return Position after the closing quote on success; string::npos on failure.
 */
size_t OemVehicleHvacPlatformXMLParser::getFloatData(const string& readStr,
                                                       const string& target,
                                                       size_t         readPos,
                                                       float*         val) const
{
    /* Search for the target token in the XML line starting at readPos */
    const size_t pos = readStr.find(target, readPos);
    /* Return npos if the attribute token was not found in this line */
    if (pos == string::npos)
    {
        /* Return npos to indicate that the target attribute was absent */
        return string::npos;
    }
    /* Calculate the position of the attribute value after the token */
    const size_t valStart = pos + target.size();
    /* Search for the closing single-quote that terminates the attribute value */
    const size_t valEnd   = readStr.find('\'', valStart);
    /* Return npos and log a warning if the closing quote was not found */
    if (valEnd == string::npos)
    {
        /* Log a warning that the closing quote is missing for this attribute */
        ALOGW("Platform_HVAC [XML] getFloatData: closing quote not found for \"%s\"",
              target.c_str());
        /* Return npos to indicate a malformed attribute value */
        return string::npos;
    }
    /* Extract the attribute value substring from between the quotes */
    const string valStr = readStr.substr(valStart, valEnd - valStart);
    /* Obtain a C-string pointer to the start of the value string */
    const char* start = valStr.c_str();
    /* Declare a pointer that strtof will advance past parsed characters */
    char*       end   = nullptr;
    /* Convert the value string to a float */
    const float parsed = strtof(start, &end);
    /* Return npos and log a warning if no characters were successfully parsed */
    if (end == start)
    {
        /* Log a warning that the attribute value could not be parsed as a float */
        ALOGW("Platform_HVAC [XML] getFloatData: parse error for \"%s\" value=\"%s\"",
              target.c_str(), valStr.c_str());
        /* Return npos to indicate a float parse failure */
        return string::npos;
    }
    /* Write the parsed float value through the output pointer */
    *val = parsed;
    /* Return the position immediately after the closing quote */
    return valEnd + 1U;
}

/**
 * @brief Extracts a single-quoted string attribute value (non-numeric).
 * @details This function is responsible for:
 *          - Locating target within readStr starting at readPos.
 *          - Copying the substring between the following quote pair into val
 *            verbatim (no numeric conversion).
 *          - Logging a warning and returning string::npos if no closing quote is found.
 * @param readStr The raw XML line to search.
 * @param target The attribute name/prefix to search for (e.g. "access='").
 * @param readPos The offset within readStr to begin the search from.
 * @param val Output parameter receiving the parsed string value.
 * @return Position after the closing quote on success; string::npos on failure.
 */
size_t OemVehicleHvacPlatformXMLParser::getStringData(const string& readStr,
                                                        const string& target,
                                                        size_t         readPos,
                                                        string&        val) const
{
    /* Search for the target token in the XML line starting at readPos */
    const size_t pos = readStr.find(target, readPos);
    /* Return npos if the attribute token was not found in this line */
    if (pos == string::npos)
    {
        /* Return npos to indicate that the target attribute was absent */
        return string::npos;
    }
    /* Calculate the position of the attribute value after the token */
    const size_t valStart = pos + target.size();
    /* Search for the closing single-quote that terminates the attribute value */
    const size_t valEnd   = readStr.find('\'', valStart);
    /* Return npos and log a warning if the closing quote was not found */
    if (valEnd == string::npos)
    {
        /* Log a warning that the closing quote is missing for this attribute */
        ALOGW("Platform_HVAC [XML] getStringData: closing quote not found for \"%s\"",
              target.c_str());
        /* Return npos to indicate a malformed attribute value */
        return string::npos;
    }
    /* Extract the attribute value string verbatim from between the quotes */
    val = readStr.substr(valStart, valEnd - valStart);
    /* Return the position immediately after the closing quote */
    return valEnd + 1U;
}

}  /* namespace hvac_platform */
}  /* namespace impl */
}  /* namespace V1_0 */
}  /* namespace vehicle_m */
}  /* namespace automotive */
}  /* namespace hardware */
}  /* namespace panasonic */
}  /* namespace vendor */
