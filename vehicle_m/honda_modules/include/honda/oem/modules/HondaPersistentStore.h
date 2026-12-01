/*
 * Copyright (c) Honda Motor Co., Ltd. All rights reserved.
 *
 * HondaPersistentStore.h — where a property value that has to survive +B
 * off is kept. A binding marked persisted is saved here on every accepted
 * write and restored from here at start (HondaModuleBase).
 *
 * HondaFilePersistentStore keeps one file per property. The platform
 * persistency mechanism replaces it behind the same interface, installed
 * with HondaModuleBase::setPersistentStore(). What is kept, and why, is
 * listed in configs/persisted_properties.csv.
 */
#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace honda {
namespace oem {
namespace modules {

class IHondaPersistentStore {
public:
    virtual ~IHondaPersistentStore() = default;
    // False = nothing is kept for propId, or what is kept cannot be read.
    virtual bool load(int32_t propId, std::vector<int32_t>* values) = 0;
    virtual bool save(int32_t propId, const std::vector<int32_t>& values) = 0;
    // False = something was kept and could not be removed.
    virtual bool remove(int32_t propId) = 0;
};

// One file per property in a directory that exists and is writable,
// named by the property id in hex, holding the values as decimal text.
// A save writes a temporary file, syncs it and renames it over the old
// one, so a power loss leaves either the old value or the new one.
class HondaFilePersistentStore : public IHondaPersistentStore {
public:
    explicit HondaFilePersistentStore(std::string directory);

    bool load(int32_t propId, std::vector<int32_t>* values) override;
    bool save(int32_t propId, const std::vector<int32_t>& values) override;
    bool remove(int32_t propId) override;

private:
    std::string pathFor(int32_t propId) const;

    std::string mDirectory;
};

}  // namespace modules
}  // namespace oem
}  // namespace honda
