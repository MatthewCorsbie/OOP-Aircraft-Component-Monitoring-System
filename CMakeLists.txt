cmake_minimum_required(VERSION 3.16)
project(acms LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(ACMS_SANITISE "Build with AddressSanitizer and UndefinedBehaviorSanitizer" OFF)
option(ACMS_COVERAGE "Build with code coverage (gcov)" OFF)

# Strict warnings: the code must compile with zero warnings (NFR-02).
if(MSVC)
    add_compile_options(/W4 /WX)
else()
    add_compile_options(-Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wsign-conversion
                        -Wnon-virtual-dtor -Woverloaded-virtual -Werror)
    if(ACMS_SANITISE)
        # Compiler flags use the US spelling "sanitize" - "sanitise" is not recognised.
        add_compile_options(-fsanitize=address,undefined -fno-omit-frame-pointer)
        add_link_options(-fsanitize=address,undefined)
    endif()
    if(ACMS_COVERAGE)
        add_compile_options(--coverage -O0)
        add_link_options(--coverage)
    endif()
endif()

# All program code except main(), so the tests can use it too.
add_library(acms_core STATIC
    src/Status.cpp
    src/Validation.cpp
    src/Component.cpp
    src/Engine.cpp
    src/LandingGear.cpp
    src/ComponentManager.cpp
    src/XmlDataProvider.cpp
    src/Menu.cpp
)
# Headers live in include/ (PUBLIC so acms and acms_tests can find them too).
target_include_directories(acms_core PUBLIC include)

add_executable(acms src/main.cpp)
target_link_libraries(acms PRIVATE acms_core)

add_executable(acms_tests
    tests/TestFramework.cpp
    tests/test_component.cpp
    tests/test_engine.cpp
    tests/test_landing_gear.cpp
    tests/test_manager.cpp
    tests/test_xml.cpp
    tests/test_menu.cpp
    tests/test_main.cpp
)
target_include_directories(acms_tests PRIVATE tests)
target_link_libraries(acms_tests PRIVATE acms_core)
target_compile_definitions(acms_tests PRIVATE ACMS_DATA_DIR="${CMAKE_CURRENT_SOURCE_DIR}/data")

enable_testing()
add_test(NAME acms_tests COMMAND acms_tests)