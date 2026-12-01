/*
 * Copyright (c) Honda Motor Co., Ltd. All rights reserved.
 *
 * HondaKeyInject.cpp — see HondaKeyInject.h.
 */
#include <honda/oem/modules/HondaKeyInject.h>

#include <honda/oem/modules/HondaKeyModule.h>

#include <cerrno>
#include <climits>
#include <cstdlib>

namespace honda {
namespace oem {
namespace modules {

namespace {

struct Named {
    const char* name;
    int32_t code;
};

// <- List of keycodes _26M.
constexpr Named kKeyNames[] = {
    {"voice", 231},        {"mute", 164},        {"previous", 88},      {"next", 87},
    {"adjust-push", 131},  {"adjust-left", 133}, {"adjust-right", 134}, {"adjust-up", 135},
    {"adjust-down", 136},  {"call", 5},          {"endcall", 6},        {"ignore", 141},
};

// <- List of event codes _26M, other than the cancels.
constexpr Named kEventNames[] = {
    {"vol-down", 1001},
    {"vol-up", 1002},
    {"adjust-down-rotate", 1003},
    {"adjust-up-rotate", 1004},
};

bool parseInt(const std::string& text, int32_t* out) {
    if (text.empty()) {
        return false;
    }
    errno = 0;
    char* end = nullptr;
    const long v = std::strtol(text.c_str(), &end, 0);
    if (errno != 0 || end == nullptr || *end != '\0' || v < INT32_MIN || v > INT32_MAX) {
        return false;
    }
    *out = static_cast<int32_t>(v);
    return true;
}

template <std::size_t N>
bool codeOf(const std::string& text, const Named (&names)[N], int32_t* out) {
    for (const Named& n : names) {
        if (text == n.name) {
            *out = n.code;
            return true;
        }
    }
    return parseInt(text, out);
}

int hexDigit(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}

std::string injectKey(HondaKeyModule& m, const std::vector<std::string>& args) {
    int32_t keycode = 0;
    if (args.size() < 2U || args.size() > 3U || !codeOf(args[1], kKeyNames, &keycode) ||
        keycode <= 0) {
        return "usage: --inject-key <KEY> [down|up|press]\n";
    }
    const std::string how = args.size() == 3U ? args[2] : "press";
    if (how != "down" && how != "up" && how != "press") {
        return "usage: --inject-key <KEY> [down|up|press]\n";
    }
    std::string out;
    m.markInputLive();
    if (how != "up") {
        (void)m.onKeyRecord(kKeyActionDown, keycode);
        out += "key " + std::to_string(keycode) + " down\n";
    }
    if (how != "down") {
        (void)m.onKeyRecord(kKeyActionUp, keycode);
        out += "key " + std::to_string(keycode) + " up\n";
    }
    return out;
}

std::string injectCustom(HondaKeyModule& m, const std::vector<std::string>& args) {
    int32_t event = 0;
    int32_t repeat = 1;
    if (args.size() < 2U || args.size() > 3U || !codeOf(args[1], kEventNames, &event) ||
        event <= 0 || (args.size() == 3U && !parseInt(args[2], &repeat))) {
        return "usage: --inject-custom <EVENT> [REPEAT]\n";
    }
    (void)m.onCustomEvent(event, repeat);
    return "custom event " + std::to_string(event) + " repeat " + std::to_string(repeat) + "\n";
}

std::string sendGesture(HondaKeyModule& m, const std::vector<uint8_t>& payload) {
    m.markInputLive();
    if (!m.onGestureResult(payload.data(), payload.size())) {
        return "gesture not taken: the payload is " + std::to_string(payload.size()) +
               " bytes, not 16\n";
    }
    static const char kHex[] = "0123456789abcdef";
    std::string out = "gesture ";
    for (uint8_t b : payload) {
        out += kHex[b >> 4];
        out += kHex[b & 0x0F];
    }
    return out + "\n";
}

std::string injectGesture(HondaKeyModule& m, const std::vector<std::string>& args) {
    static const char kUsage[] =
        "usage: --inject-gesture <A-J> <push|longpush|release|swipe> [COUNT] [--dynamic]\n";
    std::vector<std::string> rest(args.begin() + 1, args.end());
    bool dynamic = false;
    if (!rest.empty() && rest.back() == "--dynamic") {
        dynamic = true;
        rest.pop_back();
    }
    int32_t count = 0;
    if (rest.size() < 2U || rest.size() > 3U || rest[0].size() != 1U ||
        (rest.size() == 3U && !parseInt(rest[2], &count))) {
        return kUsage;
    }
    if (rest[1] == "swipe" && rest.size() == 2U) {
        count = 1;
    }
    std::vector<uint8_t> payload;
    if (!hondaGesturePayload(rest[0][0], rest[1], count, dynamic, &payload)) {
        return kUsage;
    }
    return sendGesture(m, payload);
}

std::string injectGestureRaw(HondaKeyModule& m, const std::vector<std::string>& args) {
    if (args.size() != 2U || args[1].size() % 2U != 0U) {
        return "usage: --inject-gesture-raw <32 hex digits>\n";
    }
    std::vector<uint8_t> payload;
    for (std::size_t i = 0U; i < args[1].size(); i += 2U) {
        const int hi = hexDigit(args[1][i]);
        const int lo = hexDigit(args[1][i + 1U]);
        if (hi < 0 || lo < 0) {
            return "usage: --inject-gesture-raw <32 hex digits>\n";
        }
        payload.push_back(static_cast<uint8_t>((hi << 4) | lo));
    }
    return sendGesture(m, payload);
}

}  // namespace

bool hondaGesturePayload(char area, const std::string& gesture, int32_t count, bool dynamic,
                         std::vector<uint8_t>* payload) {
    if (area >= 'a' && area <= 'j') {
        area = static_cast<char>(area - 'a' + 'A');
    }
    if (area < 'A' || area > 'J' || count < 0 || count > 0xFF) {
        return false;
    }
    uint32_t pattern = 0U;
    if (gesture == "push") {
        pattern = kGesturePush;
    } else if (gesture == "longpush") {
        pattern = kGestureLongPush;
    } else if (gesture == "swipe") {
        pattern = kGestureSwipe;
    } else if (gesture != "release") {
        return false;
    }
    payload->assign(kGestureResultSize, 0U);
    uint8_t* side = payload->data() + (dynamic ? 0U : kGestureMultimediaOffset);
    side[0] = static_cast<uint8_t>(pattern >> 24);
    side[1] = static_cast<uint8_t>(pattern >> 16);
    side[2] = static_cast<uint8_t>(pattern >> 8);
    side[3] = static_cast<uint8_t>(pattern);
    side[4] = gesture == "swipe" ? static_cast<uint8_t>(count) : 0U;
    side[5] = static_cast<uint8_t>(area - 'A' + 1);
    return true;
}

bool hondaKeyDebugCommand(const std::vector<std::string>& args, std::string* out) {
    if (args.empty()) {
        return false;
    }
    const std::string& option = args[0];
    if (option != "--inject-key" && option != "--inject-custom" && option != "--inject-gesture" &&
        option != "--inject-gesture-raw") {
        return false;
    }
    HondaKeyModule* const m = HondaKeyModule::instance();
    if (m == nullptr) {
        *out = "honda_key is not running: nothing injected\n";
    } else if (option == "--inject-key") {
        *out = injectKey(*m, args);
    } else if (option == "--inject-custom") {
        *out = injectCustom(*m, args);
    } else if (option == "--inject-gesture") {
        *out = injectGesture(*m, args);
    } else {
        *out = injectGestureRaw(*m, args);
    }
    return true;
}

std::string hondaKeyDebugHelp() {
    std::string help =
        "--inject-key <KEY> [down|up|press]: an HW key through honda_key (press: down, up);\n"
        "    KEY is a keycode or one of";
    for (const Named& n : kKeyNames) {
        help += std::string(" ") + n.name;
    }
    help +=
        "\n--inject-custom <EVENT> [REPEAT]: an HW_CUSTOM_INPUT event, repeat 1 by default;\n"
        "    EVENT is an event code or one of";
    for (const Named& n : kEventNames) {
        help += std::string(" ") + n.name;
    }
    help +=
        "\n--inject-gesture <A-J> <push|longpush|release|swipe> [COUNT] [--dynamic]: a\n"
        "    GestureJudgementResultNtf for the Multimedia (or Dynamic) pad\n"
        "--inject-gesture-raw <32 hex digits>: a GestureJudgementResultNtf as is\n";
    return help;
}  // GCOVR_EXCL_LINE: the string's cleanup landing pad

}  // namespace modules
}  // namespace oem
}  // namespace honda
