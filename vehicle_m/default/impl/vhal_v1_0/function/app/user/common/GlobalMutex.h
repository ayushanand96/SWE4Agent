#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_GlobalMutex_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_GlobalMutex_H_

#include <mutex>

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace user {

// inlineキーワードを使用して一意性を保つ
inline std::mutex& getGlobalMutex() {
    extern std::mutex globalMutex; // MISRA C++-2008 Rule 3-1-1 CID:5660834
    return globalMutex;
}

}  // namespace user
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor

#endif // vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_GlobalMutex_H_
