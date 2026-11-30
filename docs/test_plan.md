# Test Plan and Summary

## 1. Approach
* **Requirements-based:** every test names the requirement(s) it checks. `tools/check_traceability.py` confirms that every requirement has a test and that no test names a requirement that does not exist (`traceability.md`).
* **Automated:** `acms_tests` runs all 74 tests in under a second. `tools/run_checks.sh` runs them on two compilers and with memory checkers.
* **Results with expected and actual values:** the test framework records both for every check. `acms_tests --report docs/test_results.md` writes the full results table.

## 2. Test levels

| Level | File | Tests | What it covers |
|---|---|---|---|
| Unit | `test_component.cpp` | 11 | Shared behaviour; runs the same checks on Engine **and** LandingGear through a `Component` reference (polymorphism) |
| Unit | `test_engine.cpp` | 9 | Engine readings and thresholds |
| Unit | `test_landing_gear.cpp` | 11 | Landing gear readings, cycles and thresholds |
| Unit / integration | `test_manager.cpp` | 9 | Adding, finding, duplicates, capacity, report, performance |
| Integration | `test_xml.cpp` | 16 | Loading files: valid, invalid, attacks, cut-off files |
| System | `test_menu.cpp` | 18 | The whole program driven by typed-in text, checking what it prints |
| **Total** | | **74** | |

## 3. Test design techniques

| Technique | Example |
|---|---|
| **Equivalence partitioning:** one test per class of input (valid, too big, too small, not a number) | TC-E06 (out-of-range readings), TC-X05 (`12abc`, `12,5`) |
| **Boundary value analysis:** test just below, on, and just above every limit | TC-E02: EGT 899.9 → Normal, 900 → Advisory, 949.9 → Advisory, 950 → Maintenance Required |
| **Error guessing:** inputs that commonly break programs | NaN (TC-E07), Windows line endings (TC-S11), "billion laughs" XML (TC-X07), input ending suddenly (TC-S07) |
| **State-based testing:** following a component through its states | TC-S02: Unknown → Normal → Advisory; TC-S14: Maintenance Required → Normal |
| **Robustness:** every cut-off version of the sample file must be rejected | TC-X13 |

## 4. Test categories

| Category | Meaning | Count |
|---|---|---|
| Normal | Valid input, expected behaviour | 26 |
| Boundary | On or next to a limit | 14 |
| Invalid | Bad input must be rejected with nothing changed | 28 |
| Robustness | Unusual conditions (cut-off files, end of input, null) | 6 |

## 5. Other checks (`tools/run_checks.sh`)

| Check | Result |
|---|---|
| GCC build, warnings treated as errors + tests | 74/74 pass, 0 warnings |
| Clang build, warnings treated as errors + tests | 74/74 pass, 0 warnings |
| AddressSanitizer + UndefinedBehaviourSanitizer + tests | 74/74 pass, no errors |
| Valgrind memory check | 0 errors, 0 leaks |
| Code coverage (gcov) | **98.7 % of lines**, 86 % of branches |
| Traceability | 39 requirements, 0 problems |
| Program started with the sample file (IF-04) | Loads 6 components |

**Coverage notes.** The coverage check was useful. The first run showed that "record maintenance" from the menu had *never* been run successfully by any test, and neither had the landing-gear-only options with an engine selected. Seven tests were added (TC-S14..S18, TC-X16, TC-C11, TC-G11). The 7 lines still not run are:
* Two "input ended" returns in `Menu.cpp`.
* A `return` after a `switch` that already covers every case (`Status.cpp`).
* Four one-line functions in header files. gcov counts these against the test program instead of the library, so this is a measuring quirk, not untested code.

The branch figure is lower because gcov also counts hidden branches the compiler adds, for example for exceptions inside `std::string` operations.

## 6. Results
All 74 tests pass. Full table with expected and actual values: `test_results.md`. Defects found during testing: `defect_log.md`.
