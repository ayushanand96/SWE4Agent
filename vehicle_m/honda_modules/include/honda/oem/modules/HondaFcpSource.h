/*
 * Copyright (c) Honda Motor Co., Ltd. All rights reserved.
 *
 * HondaFcpSource.h — reads FCP items (the vehicle configuration Honda's
 * variant coding provides) for the modules that serve them.
 */
#pragma once

#include <cstdint>
#include <functional>
#include <map>
#include <memory>
#include <string>
#include <vector>

namespace honda {
namespace oem {
namespace modules {

class IHondaFcpSource {
public:
  // result: 0 when the items were read (FCP_RSLT_OK), otherwise the HAL's
  // code or -1 when the HAL could not be reached. items: the value of each
  // requested item the answer carried, by item name.
  using Done = std::function<void(int32_t result, const std::map<std::string, std::string> &items)>;

  virtual ~IHondaFcpSource() = default;
  // Requests the items; `done` runs once, on any thread, possibly before
  // read() returns.
  virtual void read(const std::vector<std::string> &items, Done done) = 0;
};

// com.honda.hardware.automotive.variantcoding.IFCPDataExt/default
// (GetFCPWord / notifyFCPWord) in the vendor build; null on host.
std::shared_ptr<IHondaFcpSource> makeHondaFcpSource();

}  // namespace modules
}  // namespace oem
}  // namespace honda
