/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */

#include "GlobalMutex.h"

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace user {

std::mutex globalMutex; // グローバルミューテックスの定義 MISRA C++-2008 Rule 3-1-1 CID:5660834

}  // namespace user
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor