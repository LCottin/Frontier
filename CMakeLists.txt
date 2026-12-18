cmake_minimum_required(VERSION 3.25)

project(Frontier
    LANGUAGES CXX
    VERSION 0.1.0
)

# Use ccache when available
find_program(CCACHE_PROGRAM ccache)
if(CCACHE_PROGRAM AND NOT CMAKE_CXX_COMPILER_LAUNCHER)
    set(CMAKE_CXX_COMPILER_LAUNCHER ${CCACHE_PROGRAM} CACHE STRING "C++ compiler launcher")
endif()

set(CMAKE_CXX_STANDARD              20)
set(CMAKE_CXX_STANDARD_REQUIRED     ON)
set(CMAKE_CXX_EXTENSIONS            OFF)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

if(CMAKE_SYSTEM_NAME STREQUAL "Windows")
    set(FRONTIER_PLATFORM windows)
else()
    set(FRONTIER_PLATFORM linux)
endif()

message(STATUS "Frontier platform: ${FRONTIER_PLATFORM}")

# Third-party code is fetched BEFORE the project warning flags are set.
# add_compile_options() only affects directories added after it, so godot-cpp
# is built with its own flags instead of our strict ones (-Wold-style-cast,
# -Wconversion, ...) that it was never written to satisfy.
if(BUILD_GODOT_RENDERING)
    include(FetchContent)

    # Keep exceptions enabled: the core (World, NeedsSystem) throws, and
    # godot-cpp would otherwise propagate -fno-exceptions to our GUI targets.
    set(GODOTCPP_DISABLE_EXCEPTIONS OFF CACHE BOOL "" FORCE)

    # Treat godot-cpp headers as SYSTEM so their warnings don't hit our code
    set(GODOTCPP_SYSTEM_HEADERS ON CACHE BOOL "" FORCE)

    FetchContent_Declare(
        godot_cpp
        GIT_REPOSITORY https://github.com/godotengine/godot-cpp.git
        GIT_TAG godot-4.5-stable
        GIT_SHALLOW TRUE
        SYSTEM
    )

    FetchContent_MakeAvailable(godot_cpp)
endif()

add_compile_options(
    -Wall
    -Wextra
    -Wpointer-arith
    -Wcast-qual
    -Wshadow
    -Wdeprecated
    -Wundef
    -Wredundant-decls
    -Wconversion
    -Wsign-conversion
    -Wnon-virtual-dtor
    -Wold-style-cast
    -Woverloaded-virtual
    -Wnull-dereference
    -Wdouble-promotion
    -Wformat=2
)

if(ENABLE_COVERAGE)
    if(FRONTIER_PLATFORM STREQUAL "windows")
        message(WARNING "Coverage is not supported for the Windows cross-build, ignoring")
    else()
        add_compile_options(--coverage -fcondition-coverage -O0 -g)
        add_link_options(--coverage)
    endif()
endif()

# Static runtime on Windows so Godot doesn't need the MinGW DLLs
if(FRONTIER_PLATFORM STREQUAL "windows")
    add_link_options(-static-libgcc -static-libstdc++ -static)
endif()

set(BIN_DIR                        ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${BIN_DIR})

if(BUILD_UNIT_TESTS OR BUILD_INTEGRATION_TESTS)
    include(FetchContent)

    FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG v1.17.0
        GIT_SHALLOW TRUE
        SYSTEM
    )

    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

    FetchContent_MakeAvailable(googletest)
    enable_testing()

    if(BUILD_INTEGRATION_TESTS)
        add_subdirectory(integration)
    endif()
endif()

add_subdirectory(dev)
