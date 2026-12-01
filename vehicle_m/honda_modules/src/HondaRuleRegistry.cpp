/*
 * Copyright (c) Honda Motor Co., Ltd. All rights reserved.
 *
 * HondaRuleRegistry.cpp — R02–R13 edge-rule kill switches.
 *
 * Lookup order (first hit wins):
 *   1. Android system property  persist.vendor.honda.vhal.rule.<ID>.enabled
 *      (target builds only — __ANDROID__)
 *   2. Environment variable     HONDA_VHAL_RULE_<ID>_ENABLED
 *      (host builds and unit tests)
 *   3. Default: enabled — a rule must be explicitly switched off.
 *
 * Values 0 / false / off / no (any case) disable the rule; anything
 * else, including an empty value, leaves it enabled.
 */
#include <honda/oem/modules/HondaRuleRegistry.h>

#include <cstdlib>
#include <cstring>
#include <string>

#if defined(__ANDROID__)
#include <sys/system_properties.h>
#endif

namespace honda {
namespace oem {
namespace modules {

namespace {

bool isFalsey(const char* v) {
    return std::strcmp(v, "0") == 0 || std::strcmp(v, "false") == 0 ||
           std::strcmp(v, "FALSE") == 0 || std::strcmp(v, "off") == 0 ||
           std::strcmp(v, "OFF") == 0 || std::strcmp(v, "no") == 0 ||
           std::strcmp(v, "NO") == 0;
}

}  // namespace

HondaRuleRegistry& HondaRuleRegistry::instance() {
    static HondaRuleRegistry sInstance;
    return sInstance;
}

bool HondaRuleRegistry::isRuleEnabled(const char* ruleId) const {
#if defined(__ANDROID__)
    std::string sysprop = "persist.vendor.honda.vhal.rule.";
    sysprop += ruleId;
    sysprop += ".enabled";
    char value[PROP_VALUE_MAX] = {};
    if (__system_property_get(sysprop.c_str(), value) > 0) {
        return !isFalsey(value);
    }
#endif
    std::string key = "HONDA_VHAL_RULE_";
    key += ruleId;
    key += "_ENABLED";
    const char* v = std::getenv(key.c_str());
    if (v == nullptr) {
        return true;  // default: every rule active
    }
    return !isFalsey(v);
}

}  // namespace modules
}  // namespace oem
}  // namespace honda
