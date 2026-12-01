/*
 * HondaBackupInitializeFlag.cpp — HONDA_BACKUP_INITIALIZE_FLAG (Backup r2.01)
 * in HondaBootshutdownModule.
 *
 *   - TRUE (completed) / FALSE (incomplete): whether the data to be
 *     initialized at +B OFF has been initialized; initial TRUE
 *   - the last value written is kept (IHondaPersistentStore) and published
 *     again at the next start
 *   - plusBOn(): this start follows a +B OFF; the property reads FALSE, and
 *     that is kept until the app writes TRUE
 *   - every get and every accepted set logs the sheet's row
 *   - every write of the flag (a set, a +B ON) and the logged get hold
 *     gBackupMutex, so the property and its kept copy cannot disagree and a
 *     get logs the value it returned
 */
#ifdef LOG_TAG
#undef LOG_TAG
#endif
#define LOG_TAG "HondaBootshutdownModule"

#include "HondaBootshutdownModule.h"

#include <honda/oem/modules/HondaPersistentStore.h>

#include <cstdio>
#include <mutex>
#include <string>
#include <vector>

#if defined(__ANDROID__)
#include <log/log.h>
#define HONDA_BACKUP_ERROR(tag, msg) \
    ((void)__android_log_print(ANDROID_LOG_ERROR, (tag), "%s", (msg)))
#else
#define HONDA_BACKUP_ERROR(tag, msg) ((void)std::fprintf(stderr, "E/%s: %s\n", (tag), (msg)))
#endif

namespace honda {
namespace oem {
namespace modules {

namespace {

constexpr int32_t kBackupInitializeFlag = 0x21202100;
constexpr int32_t kIncomplete = 0;

// The module plusBOn() acts on, a +B ON reported before it exists, and every
// write of the flag.
std::mutex gBackupMutex;
HondaBootshutdownModule *gBackupOwner = nullptr;
bool gPlusBOnPending = false;

const char *flagText(const std::vector<int32_t> &value) {
  return !value.empty() && value[0] != 0 ? "true" : "false";
}

}  // namespace

void HondaBootshutdownModule::backupFlagCreated() {
  restorePersisted();
  std::lock_guard<std::mutex> lock(gBackupMutex);
  gBackupOwner = this;
  if (gPlusBOnPending) {
    gPlusBOnPending = false;
    markBackupIncomplete();
  }
}

void HondaBootshutdownModule::backupFlagDestroyed() {
  std::lock_guard<std::mutex> lock(gBackupMutex);
  if (gBackupOwner == this) {
    gBackupOwner = nullptr;
  }
}

void HondaBootshutdownModule::plusBOn() {
  std::lock_guard<std::mutex> lock(gBackupMutex);
  if (gBackupOwner == nullptr) {
    gPlusBOnPending = true;
    return;
  }
  gBackupOwner->markBackupIncomplete();
}

void HondaBootshutdownModule::markBackupIncomplete() {
  // Kept before it is published, so an app acting on FALSE finds it kept.
  VehiclePropValue value{};
  value.prop = kBackupInitializeFlag;
  value.value.int32Values = {kIncomplete};
  IHondaPersistentStore *store = persistentStore();
  if (store != nullptr && !store->save(kBackupInitializeFlag, value.value.int32Values)) {
    HONDA_BACKUP_ERROR(logTag(), "HONDA_BACKUP_INITIALIZE_FLAG not kept: the persistent store refused it");
  }
  (void)writeAndNotify(value);
}

void HondaBootshutdownModule::logBackupFlag(const char *operation,
                                            const std::vector<int32_t> &value) {
  // HAPPI Common r26: the same line again from the same thread is not output.
  static thread_local std::string tlsLastLine;
  char line[64];
  (void)std::snprintf(line, sizeof(line), "%s HONDA_BACKUP_INITIALIZE_FLAG=%s", operation,
                      flagText(value));
  if (tlsLastLine == line) {
    return;
  }
  tlsLastLine = line;
  emitSpecLog(line);
}

bool HondaBootshutdownModule::isBackupFlag(int32_t propId) {
  return propId == kBackupInitializeFlag;
}

VehiclePropValuePtr HondaBootshutdownModule::backupFlagGet(const VehiclePropValue &request,
                                                           StatusCode *outStatus) {
  // No write of the flag runs between the read and the log.
  std::lock_guard<std::mutex> lock(gBackupMutex);
  VehiclePropValuePtr value = handleGet(request, outStatus);
  std::vector<int32_t> stored;
  if (readStoredInt32(kBackupInitializeFlag, 0, &stored)) {
    logBackupFlag("get", stored);
  }
  return value;
}

StatusCode HondaBootshutdownModule::backupFlagSet(const VehiclePropValue &value) {
  std::lock_guard<std::mutex> lock(gBackupMutex);
  const StatusCode status = handleSet(value);
  if (status == StatusCode::OK) {
    logBackupFlag("set", value.value.int32Values);
  }
  return status;
}

}  // namespace modules
}  // namespace oem
}  // namespace honda
