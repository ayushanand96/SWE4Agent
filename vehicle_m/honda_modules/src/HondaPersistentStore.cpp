/*
 * Copyright (c) Honda Motor Co., Ltd. All rights reserved.
 *
 * HondaPersistentStore.cpp — see HondaPersistentStore.h.
 */
#include <honda/oem/modules/HondaPersistentStore.h>

#include <cerrno>
#include <cstdio>
#include <utility>

#include <unistd.h>

namespace honda {
namespace oem {
namespace modules {

HondaFilePersistentStore::HondaFilePersistentStore(std::string directory)
    : mDirectory(std::move(directory)) {}

std::string HondaFilePersistentStore::pathFor(int32_t propId) const {
    char name[16];
    (void)std::snprintf(name, sizeof(name), "0x%08X", static_cast<unsigned>(propId));
    return mDirectory + "/" + name;
}

bool HondaFilePersistentStore::load(int32_t propId, std::vector<int32_t>* values) {
    std::FILE* f = std::fopen(pathFor(propId).c_str(), "r");
    if (f == nullptr) {
        return false;
    }
    std::vector<int32_t> read;
    int v = 0;
    int got = 0;
    while ((got = std::fscanf(f, "%d", &v)) == 1) {
        read.push_back(static_cast<int32_t>(v));
    }
    const bool clean = (got == EOF) && !std::ferror(f);
    (void)std::fclose(f);
    if (!clean || read.empty()) {
        return false;
    }
    *values = std::move(read);
    return true;
}

bool HondaFilePersistentStore::save(int32_t propId, const std::vector<int32_t>& values) {
    const std::string path = pathFor(propId);
    const std::string tmp = path + ".tmp";
    std::FILE* f = std::fopen(tmp.c_str(), "w");
    if (f == nullptr) {
        return false;
    }
    bool written = true;
    for (int32_t v : values) {
        written = written && std::fprintf(f, "%d\n", static_cast<int>(v)) > 0;
    }
    written = written && std::fflush(f) == 0 && ::fsync(::fileno(f)) == 0;
    written = (std::fclose(f) == 0) && written;
    if (!written || std::rename(tmp.c_str(), path.c_str()) != 0) {
        (void)std::remove(tmp.c_str());
        return false;
    }
    return true;
}

bool HondaFilePersistentStore::remove(int32_t propId) {
    return std::remove(pathFor(propId).c_str()) == 0 || errno == ENOENT;
}

}  // namespace modules
}  // namespace oem
}  // namespace honda
