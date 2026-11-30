# Aircraft Component Monitoring System (ACMS)

A C++17 command-line program for DN5MD0017 Assignment 2. It keeps condition data for aircraft **Engines** and **Landing Gear**, loads components from an XML file, and reports whether each one is operating normally or needs maintenance.

## Build and run

You need CMake 3.16+ and a C++17 compiler (GCC, Clang or Visual Studio).

```bash
cmake -S . -B build
cmake --build build
./build/acms data/components.xml     # run with the sample data (Windows: build\Debug\acms.exe data\components.xml)
./build/acms_tests                   # run all 74 tests
./build/acms_tests --report docs/test_results.md   # also write the results table
```

In Visual Studio Code: *File → Open → Folder*, choose this folder, then pick `acms.exe` or `acms_tests.exe` as the start-up item.

## Results
* 74/74 tests pass on GCC and Clang, with zero compiler warnings.
* No memory errors (AddressSanitiser, UBSan, Valgrind).
* All 39 requirements traced to tests.

*The thresholds are example values for a prototype, not from any aircraft manual. Advisory use only.*
