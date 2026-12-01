/*
 * Copyright (c) Honda Motor Co., Ltd. All rights reserved.
 *
 * HondaFcpSource.cpp — IHondaFcpSource over the vendor variant-coding HAL,
 * com.honda.hardware.automotive.variantcoding.IFCPDataExt/default
 * (HAPPIDesignSpecification(FCPDataExt) r1.02): GetFCPWord with the item
 * names, the answer through IFCPDataExtCallback.notifyFCPWord.
 *
 * The VHAL's SELinux domain needs to be a client of
 * hal_honda_variantcoding for the service lookup and the call to succeed.
 */
#ifdef LOG_TAG
#undef LOG_TAG
#endif
#define LOG_TAG "HondaFcpSource"

#include <honda/oem/modules/HondaFcpSource.h>


#include <aidl/com/honda/hardware/automotive/variantcoding/BnFCPDataExtCallback.h>
#include <aidl/com/honda/hardware/automotive/variantcoding/IFCPDataExt.h>
#include <android/binder_manager.h>
#include <log/log.h>

#include <mutex>
#include <utility>

namespace honda {
namespace oem {
namespace modules {

namespace {

namespace vc = ::aidl::com::honda::hardware::automotive::variantcoding;

constexpr const char *kInstance = "com.honda.hardware.automotive.variantcoding.IFCPDataExt/default";

class Callback : public vc::BnFCPDataExtCallback {
public:
  explicit Callback(IHondaFcpSource::Done done) : mDone(std::move(done)) {}

  ::ndk::ScopedAStatus notifyFCPWord(int8_t result,
                                     const std::vector<vc::StFCP_GetCode> &output) override {
    std::map<std::string, std::string> items;
    for (const vc::StFCP_GetCode &code : output) {
      items[code.ReqWord] = code.OutputWord;
    }
    finish(result, items);
    return ::ndk::ScopedAStatus::ok();
  }

  void finish(int32_t result, const std::map<std::string, std::string> &items) {
    IHondaFcpSource::Done done;
    {
      std::lock_guard<std::mutex> lock(mMutex);
      done = std::move(mDone);
      mDone = nullptr;
    }
    if (done) {
      done(result, items);
    }
  }

private:
  std::mutex mMutex;
  IHondaFcpSource::Done mDone;
};

class AidlFcpSource : public IHondaFcpSource {
public:
  void read(const std::vector<std::string> &items, Done done) override {
    auto cb = ::ndk::SharedRefBase::make<Callback>(std::move(done));
    ::ndk::SpAIBinder binder(AServiceManager_checkService(kInstance));
    std::shared_ptr<vc::IFCPDataExt> hal = vc::IFCPDataExt::fromBinder(binder);
    if (hal == nullptr) {
      ALOGE("%s not available", kInstance);
      cb->finish(-1, {});
      return;
    }
    const ::ndk::ScopedAStatus status = hal->GetFCPWord(items, cb);
    if (!status.isOk()) {
      ALOGE("GetFCPWord failed: %s", status.getDescription().c_str());
      cb->finish(-1, {});
    }
  }
};

}  // namespace

std::shared_ptr<IHondaFcpSource> makeHondaFcpSource() {
  return std::make_shared<AidlFcpSource>();
}

}  // namespace modules
}  // namespace oem
}  // namespace honda


