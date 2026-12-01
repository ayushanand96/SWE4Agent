/*
 * Maintained by hand from the generator's output: it also carries
 * HONDA_BACKUP_INITIALIZE_FLAG (Backup r2.01), which the generator places
 * in the OtherECU module.
 *
 * HondaBootshutdownModule — Honda FunctionStore module for the
 * Panasonic Honda VHAL, bootshutdown domain (Option B —
 * HONDA-DOMAIN-MODULES-LLD).
 *
 * Source: HAPPI設計仕様書(Boot_Shutdown)_r4.08_JA_EN.xlsx
 * Properties: 5 (vendor, hex propIds only)
 *
 * Registered by makeAllHondaModules() BEFORE Panasonic's base module.
 * Business logic only — CAN geometry lives in signalconf_honda.xml;
 * threads / transport / store are Panasonic's.
 */
#pragma once

 #include <honda/oem/modules/HondaModuleBase.h>
 
 #include <mutex>
 #include <string>
 #include <vector>
 
 namespace honda {
 namespace oem {
 namespace modules {
 
 class HondaBootshutdownModule : public HondaModuleBase {
 public:
     HondaBootshutdownModule(
             ::honda::oem::VehiclePropertyStore* propStore,
             ::honda::oem::IVehicleHardware* vehicleHal);
 
     ~HondaBootshutdownModule() override;
 
     std::string getName() const override {
         return "honda_bootshutdown";
     }
 
     // Routing: binary search over this domain's sorted propId slice.
     bool isManagedProperty(int32_t propId) override;
 
     // Register property configs and seed the Honda bindings.
     void onCreate() override;
 
     // Read from the VehiclePropertyStore.
     VehiclePropValuePtr get(
             const VehiclePropValue& request,
             StatusCode* outStatus) override;
 
     // Process a framework-to-VHAL write.
     StatusCode set(
             const VehiclePropValue& value) override;
 
     // Process a vehicle-side update and notify subscribers.
     bool setPropertyFromVehicle(
             const VehiclePropValue& value) override;
 
     /*
      * Publishes HONDA_POWER_TIMER_EVENT (0x21414103), which this module
      * owns, with the four slots HondaPowerTimerManager keeps. False when
      * the module is not registered yet or the store refused the value.
      */
     static bool publishPowerTimerEvent(const std::vector<int32_t>& slots);

     // +B ON: this start follows a +B OFF, so HONDA_BACKUP_INITIALIZE_FLAG
     // reads FALSE (incomplete) and keeps it until the app writes TRUE. Called
     // before the module exists, it is applied once the module is created.
     static void plusBOn();
 
 private:
     // HONDA_BACKUP_INITIALIZE_FLAG (HondaBackupInitializeFlag.cpp).
     void backupFlagCreated();
     void backupFlagDestroyed();
     void markBackupIncomplete();
     void logBackupFlag(const char *operation, const std::vector<int32_t> &value);
  static bool isBackupFlag(int32_t propId);
  VehiclePropValuePtr backupFlagGet(const VehiclePropValue &request, StatusCode *outStatus);
  StatusCode backupFlagSet(const VehiclePropValue &value);
     /*
      * The registered instance, for publishPowerTimerEvent(). Set by the
      * constructor and cleared by the destructor; never used to create
      * a second module.
      */
     static HondaBootshutdownModule* sInstance;
     // HONDA_INTERNAL_STATE_REPORT and HONDA_POWER_GUIDE_DISP as last
     // logged; setPropertyFromVehicle() can be called from more than one
     // inbound thread.
     std::mutex mReportLogMutex;
     std::vector<int32_t> mReportLogged;
     std::vector<int32_t> mGuideDispLogged;
 };
 
 }  // namespace modules
 }  // namespace oem
 }  // namespace honda
