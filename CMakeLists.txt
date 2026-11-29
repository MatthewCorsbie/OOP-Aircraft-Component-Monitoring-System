cmake_minimum_required(VERSION 3.16)
project(acms LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Strict warnings: the code must compile with zero warnings (NFR-02).
if(MSVC)
    add_compile_options(/W4 /WX)
else()
    add_compile_options(-Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wsign-conversion
                        -Wnon-virtual-dtor -Woverloaded-virtual -Werror)
endif()

add_executable(acms
    src/main.cpp
    src/Status.cpp
    src/Validation.cpp
    src/Component.cpp
    src/Engine.cpp
    src/LandingGear.cpp
    src/ComponentManager.cpp
    src/XmlDataProvider.cpp
    src/Menu.cpp
)
target_include_directories(acms PRIVATE include)