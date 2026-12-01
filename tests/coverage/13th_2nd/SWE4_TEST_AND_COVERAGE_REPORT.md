# SWE.4 milestone report for 13th_2nd

Report generated on 2026-12-01 15:18:41 IST (+0530)

The shared host run passed 6 suites with 722 test executions. Coverage is measured per C++ source file. Multiple features can share a domain. Feature rows record milestone assignments, with no feature-specific coverage claim.

| Feature | Source domain |
| --- | --- |
| VendorVehicleProperty-SEAT | `honda_modules/domains/seat` |
| VehicleProperty-WINDOW | `honda_modules/domains/window` |
| VehicleProperty-SEAT | `honda_modules/domains/seat` |
| VendorVehicleProperty-WINDOW | `honda_modules/domains/window` |
| Vehicle_Property-ADAS_Assistant | `honda_modules/domains/adas_assistant` |
| Vehicle_Property-METER_Common | `honda_modules/domains/meter` |
| Vehicle_Property-CORE_Common | `honda_modules/domains/core` |
| Vehicle_Property-MSC_Vehicle_settings | `honda_modules/domains/msc` |
| VehicleProperty-OtherECU | `honda_modules/domains/aosp_other_ecu` |
| VehicleProperty-INT.LIGHT | `honda_modules/domains/int_light` |
| WirelessCharger | `honda_modules/domains/otherecu` |
| Vehicle_Property-METER_Language | `honda_modules/domains/meter` |
| VehicleProperty-HondaTrailInfotainment_METER | `honda_modules/domains/meter` |
| VehicleProperty-HondaLinkService_METER | `honda_modules/domains/meter` |
| TripComputer | `honda_modules/domains/meter` |
| VehicleProperty - SystemUpdate | `honda_modules/domains/otherecu` |
| Vehicle_Property-TPMS_Vehicle_settings | `honda_modules/domains/otherecu` |
| Vehicle_Property-SCMS_Vehicle_settings | `honda_modules/domains/vehicle_settings` |
| Vehicle_Property-PTG_Vehicle_settings | `honda_modules/domains/vehicle_settings` |
| Vehicle_Property-PHDDR_Vehicle_settings | `honda_modules/domains/vehicle_settings` |
| Vehicle_Property-ELM_Vehicle_settings | `honda_modules/domains/vehicle_settings` |
| Vehicle_Property-EAS_Vehicle_settings | `honda_modules/domains/otherecu` |
| ParkingSensor | `honda_modules/domains/otherecu` |
| DriveRange | `honda_modules/domains/otherecu` |
| Vehicle_Property-MVC_Vehicle_settings | `honda_modules/domains/mvc` |
| VendorVehicleProperty-METER(HPA) | `honda_modules/domains/meter` |
| VendorVehicleProperty-INT.LIGHT | `honda_modules/domains/int_light` |
| VehicleProperty-HPA_ADAS | `honda_modules/domains/adas` |

| Source file | Executed lines | Executed branches |
| --- | ---: | ---: |
| `HondaAdasModule.cpp` | 184/185 (99.5%) | 10/10 (100.0%) |
| `HondaAdasAssistantModule.cpp` | 120/122 (98.4%) | 78/85 (91.8%) |
| `HondaAospOtherEcuModule.cpp` | 612/612 (100.0%) | 610/626 (97.4%) |
| `HondaCoreModule.cpp` | 175/175 (100.0%) | 11/11 (100.0%) |
| `HondaIntLightModule.cpp` | 257/257 (100.0%) | 21/25 (84.0%) |
| `HondaIntLightUnit.cpp` | 487/497 (98.0%) | 560/639 (87.6%) |
| `HondaMeterModule.cpp` | 5580/5600 (99.6%) | 259/291 (89.0%) |
| `HondaMscModule.cpp` | 248/248 (100.0%) | 1/1 (100.0%) |
| `HondaMvcModule.cpp` | 315/315 (100.0%) | 23/23 (100.0%) |
| `HondaOtherecuModule.cpp` | 1895/1910 (99.2%) | 147/170 (86.5%) |
| `HondaSeatMemory.cpp` | 122/126 (96.8%) | 112/129 (86.8%) |
| `HondaSeatModule.cpp` | 178/184 (96.7%) | 89/114 (78.1%) |
| `HondaSeatMove.cpp` | 159/197 (80.7%) | 131/203 (64.5%) |
| `HondaVehicleSettingsModule.cpp` | 1972/2027 (97.3%) | 122/184 (66.3%) |
| `HondaWindowModule.cpp` | 152/152 (100.0%) | 18/21 (85.7%) |
| `HondaWindowUnit.cpp` | 541/555 (97.5%) | 562/721 (77.9%) |

[HTML coverage](coverage_report.html) · [LCOV](lcov.info) · [Shared host run](../host_run.log)
