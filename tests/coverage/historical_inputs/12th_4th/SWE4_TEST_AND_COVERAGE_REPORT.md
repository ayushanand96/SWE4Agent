# SWE.4 unit test and coverage report: 12th_4th

Date: 2026-11-13 (Asia/Calcutta)

New suite: **173 passed, 0 failed**. Compiler: `g++ (GCC) 16.2.0`; `--coverage`, C++17.
Historical meter, BCM and quickcontrol profiles are reused as requested; they were not rerun.
Historical test pass/fail status is not established by this execution.

| Module | Executed lines | Executed branches | Provenance |
| --- | --- | --- | --- |
| `honda_modules/domains/quickcontrol/HondaQuickcontrolModule.cpp` | 1687 / 1687 (100.0%) | 32 / 32 (100.0%) | Reused: 12th_4th snapshot |
| `honda_modules/domains/meter/HondaMeterModule.cpp` | 4927 / 4947 (99.6%) | 258 / 290 (89.0%) | Reused: 12th_4th snapshot |
| `honda_modules/domains/bcm/HondaBcmModule.cpp` | 995 / 996 (99.9%) | 56 / 56 (100.0%) | Reused: 12th_4th snapshot |
| `honda_modules/domains/aosp_meter/HondaAospMeterModule.cpp` | 320 / 320 (100.0%) | 379 / 419 (90.5%) | Measured: extended suite |
| `honda_modules/domains/aosp_other_ecu/HondaAospOtherEcuModule.cpp` | 610 / 610 (100.0%) | 678 / 754 (89.9%) | Measured: extended suite |

Branch totals exclude compiler exception edges, following the existing generator.
Line coverage measures executed source lines and does not establish exhaustive requirements coverage.
Generated binding-table initializers contribute executable lines to these totals.
Reused line counts and branch summaries are preserved from the existing `12th_4th` LCOV and provenance JSON.
LCOV exports line data only; branch totals are shown in this report. Historical branch counts come from the preserved provenance JSON.

Artifacts: [HTML report](coverage_report.html), [LCOV](lcov.info),
[test inventory](../../NEW_DOMAIN_TEST_SPECIFICATION.md),
[branch review](../../BRANCH_COVERAGE_REVIEW.md),
[test output](../../build_extended/test_results.log).

Reproduce from tests: `make extended BUILD_DIR=build_extended`, run
`build_extended/extended_domains_swe4_tests > build_extended/test_results.log 2>&1`,
then `python generate_extended_coverage.py` with matching GCC and gcov on PATH.

Host tests replace external I/O and scheduling; hardware integration and real timer concurrency
remain separate validation activities. Review the HTML uncovered lines before signing off coverage goals.

<!-- milestone-module-scope:start -->
## 12th_4th module scope

Source files are matched by config directory against this milestone’s LCOV line records. A file can appear for multiple modules in a shared directory. These records establish source-file coverage only. Module and property coverage requires evidence that identifies each module or property.

| Module Name | Config Location | Source files in milestone LCOV |
| --- | --- | --- |
| VehicleProperty-METER | `honda_modules/domains/aosp_meter` | HondaAospMeterModule.cpp |
| QuickControl | `honda_modules/domains/quickcontrol` | HondaQuickcontrolModule.cpp |
| VehicleProperty-OtherECU | `honda_modules/domains/aosp_other_ecu` | HondaAospOtherEcuModule.cpp |
| DriverDistraction | `honda_modules/domains/bcm` | HondaBcmModule.cpp |
| VehicleProperty-VEEAP | `honda_modules/domains/meter` | HondaMeterModule.cpp |
<!-- milestone-module-scope:end -->
