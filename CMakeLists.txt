
cmake_minimum_required(VERSION 3.25)

set(CMAKE_CXX_STANDARD          20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS        OFF)

set(CMAKE_CXX_COMPILER   g++-14)

option(BUILD_UNIT_TESTS         "Build unit tests"        OFF)
option(BUILD_INTEGRATION_TESTS  "Build integration tests" OFF)
option(ENABLE_COVERAGE          "Enable code coverage"    OFF)

if(ENABLE_COVERAGE)
    add_compile_options(
        --coverage
        -fcondition-coverage
        -O0
        -g
    )

    add_link_options(--coverage)
endif()

set(CMAKE_CXX_FLAGS
    "   -Wall                           \
        -Wextra                         \
        -Wpointer-arith                 \
        -Wcast-qual                     \
        -Wshadow                        \
        -Wdeprecated                    \
        -Wundef                         \
        -Wredundant-decls               \
        -Wconversion                    \
        -Wsign-conversion               \
        -std=c++20                      \
        -Wnon-virtual-dtor              \
        -Wold-style-cast                \
        -Woverloaded-virtual            \
        -Wnull-dereference              \
        -Wdouble-promotion              \
        -Wformat=2"
)

project(Frontier
    LANGUAGES CXX
    VERSION 0.1.0
)
    set(BIN_DIR                         ${CMAKE_BINARY_DIR}/bin)
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY  ${BIN_DIR})

    if (BUILD_UNIT_TESTS OR BUILD_INTEGRATION_TESTS)

        include(FetchContent)

        FetchContent_Declare(
            googletest
            GIT_REPOSITORY https://github.com/google/googletest.git
            GIT_TAG v1.17.0
        )

        # Recommended for Windows compatibility
        set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

        FetchContent_MakeAvailable(googletest)
        enable_testing()

        if (BUILD_INTEGRATION_TESTS)
            add_subdirectory(integration)
        endif()

    endif()

    add_subdirectory(dev)
