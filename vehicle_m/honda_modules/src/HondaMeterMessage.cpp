/*
 * Copyright (c) Honda Motor Co., Ltd. All rights reserved.
 *
 * HondaMeterMessage.cpp — see HondaMeterMessage.h.
 */
#include <honda/oem/modules/HondaMeterMessage.h>

#include <cstring>
#include <limits>

namespace honda {
namespace oem {
namespace modules {

namespace {

constexpr std::size_t kMaxCount = std::numeric_limits<uint16_t>::max();

template <typename T>
void putLe(std::vector<uint8_t>* out, T value) {
    using U = typename std::make_unsigned<T>::type;
    U u = static_cast<U>(value);

    for (std::size_t i = 0U; i < sizeof(T); ++i) {
        out->push_back(static_cast<uint8_t>(u & 0xFFU));
        u = static_cast<U>(u >> 8U);
    }
}

class Reader {
public:
    explicit Reader(const std::vector<uint8_t>& in) : mIn(in) {}

    template <typename T>
    bool get(T* value) {
        using U = typename std::make_unsigned<T>::type;

        if (mIn.size() - mPos < sizeof(T)) {
            return false;
        }
        U u = 0;
        for (std::size_t i = 0U; i < sizeof(T); ++i) {
            u = static_cast<U>(u | (static_cast<U>(mIn[mPos + i]) << (8U * i)));
        }
        mPos += sizeof(T);
        *value = static_cast<T>(u);
        return true;
    }

    bool bytes(std::size_t n, const uint8_t** at) {
        if (mIn.size() - mPos < n) {
            return false;
        }
        *at = mIn.data() + mPos;
        mPos += n;
        return true;
    }

    bool atEnd() const { return mPos == mIn.size(); }

private:
    const std::vector<uint8_t>& mIn;
    std::size_t mPos = 0U;
};

}  // namespace

bool encodeMeterMessage(const HondaMeterMessage& msg, std::vector<uint8_t>* out) {
    if (out == nullptr ||
        msg.int32Values.size() > kMaxCount || msg.int64Values.size() > kMaxCount ||
        msg.floatValues.size() > kMaxCount || msg.byteValues.size() > kMaxCount ||
        msg.stringValue.size() > kMaxCount) {
        return false;
    }
    out->clear();
    putLe<uint16_t>(out, kHondaMeterMessageVersion);
    putLe<uint16_t>(out, static_cast<uint16_t>(msg.kind));
    putLe<int32_t>(out, msg.propId);
    putLe<int32_t>(out, msg.areaId);
    putLe<int32_t>(out, msg.status);
    putLe<int64_t>(out, msg.timestamp);

    putLe<uint16_t>(out, static_cast<uint16_t>(msg.int32Values.size()));
    for (int32_t v : msg.int32Values) {
        putLe<int32_t>(out, v);
    }
    putLe<uint16_t>(out, static_cast<uint16_t>(msg.int64Values.size()));
    for (int64_t v : msg.int64Values) {
        putLe<int64_t>(out, v);
    }
    putLe<uint16_t>(out, static_cast<uint16_t>(msg.floatValues.size()));
    for (float v : msg.floatValues) {
        uint32_t bits = 0U;

        std::memcpy(&bits, &v, sizeof(bits));
        putLe<uint32_t>(out, bits);
    }
    putLe<uint16_t>(out, static_cast<uint16_t>(msg.byteValues.size()));
    out->insert(out->end(), msg.byteValues.begin(), msg.byteValues.end());
    putLe<uint16_t>(out, static_cast<uint16_t>(msg.stringValue.size()));
    out->insert(out->end(), msg.stringValue.begin(), msg.stringValue.end());
    return true;
}

bool decodeMeterMessage(const std::vector<uint8_t>& in, HondaMeterMessage* out) {
    if (out == nullptr) {
        return false;
    }
    Reader r(in);
    uint16_t version = 0U;
    uint16_t kind = 0U;
    HondaMeterMessage msg;

    if (!r.get(&version) || version != kHondaMeterMessageVersion || !r.get(&kind)) {
        return false;
    }
    if (kind != static_cast<uint16_t>(HondaMeterKind::kSet) &&
        kind != static_cast<uint16_t>(HondaMeterKind::kUpdate) &&
        kind != static_cast<uint16_t>(HondaMeterKind::kFrame)) {
        return false;
    }
    msg.kind = static_cast<HondaMeterKind>(kind);
    if (!r.get(&msg.propId) || !r.get(&msg.areaId) || !r.get(&msg.status) ||
        !r.get(&msg.timestamp)) {
        return false;
    }

    uint16_t n = 0U;

    if (!r.get(&n)) {
        return false;
    }
    msg.int32Values.resize(n);
    for (int32_t& v : msg.int32Values) {
        if (!r.get(&v)) {
            return false;
        }
    }
    if (!r.get(&n)) {
        return false;
    }
    msg.int64Values.resize(n);
    for (int64_t& v : msg.int64Values) {
        if (!r.get(&v)) {
            return false;
        }
    }
    if (!r.get(&n)) {
        return false;
    }
    msg.floatValues.resize(n);
    for (float& v : msg.floatValues) {
        uint32_t bits = 0U;

        if (!r.get(&bits)) {
            return false;
        }
        std::memcpy(&v, &bits, sizeof(v));
    }

    const uint8_t* at = nullptr;

    if (!r.get(&n) || !r.bytes(n, &at)) {
        return false;
    }
    msg.byteValues.assign(at, at + n);
    if (!r.get(&n) || !r.bytes(n, &at)) {
        return false;
    }
    msg.stringValue.assign(reinterpret_cast<const char*>(at), n);
    if (!r.atEnd()) {
        return false;
    }
    *out = std::move(msg);
    return true;
}

}  // namespace modules
}  // namespace oem
}  // namespace honda
