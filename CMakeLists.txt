cmake_minimum_required(VERSION 3.25)

project(Frontier
    LANGUAGES CXX
    VERSION 0.1.0
)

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
    )

    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

    FetchContent_MakeAvailable(googletest)
    enable_testing()

    if(BUILD_INTEGRATION_TESTS)
        add_subdirectory(integration)
    endif()
endif()

add_subdirectory(dev)
