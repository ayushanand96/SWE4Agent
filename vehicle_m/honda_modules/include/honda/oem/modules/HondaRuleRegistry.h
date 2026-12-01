/*
 * Copyright (c) Honda Motor Co., Ltd. All rights reserved.
 *
 * HondaRuleRegistry.h — runtime kill switches for the Honda edge rules
 * R02–R13 (HONDA-DOMAIN-MODULES-LLD §3.3). Direct port of the daemon's
 * RuleRegistry. One shared instance, consulted by every domain module.
 *
 * A rule is ON unless explicitly disabled:
 *   - host build:  HONDA_VHAL_RULE_<ID>_ENABLED=0|false|off|no
 *   - on target:   persist.vendor.honda.vhal.rule.<ID>.enabled
 * Implementation: src/HondaRuleRegistry.cpp.
 */
#pragma once

namespace honda {
namespace oem {
namespace modules {

class HondaRuleRegistry {
public:
    static HondaRuleRegistry& instance();

    // ruleId is the short form, e.g. "R03". Unknown / unset → true.
    bool isRuleEnabled(const char* ruleId) const;

private:
    HondaRuleRegistry() = default;
};

// Readability macro for rule-gated blocks inside module methods:
//   HONDA_IF_RULE_ENABLED("R03") { ... arm confirmation timer ... }
#define HONDA_IF_RULE_ENABLED(ruleId) \
    if (::honda::oem::modules::HondaRuleRegistry::instance().isRuleEnabled(ruleId))

}  // namespace modules
}  // namespace oem
}  // namespace honda
