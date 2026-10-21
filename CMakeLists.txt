
cmake_minimum_required(VERSION 3.25)

set(CMAKE_CXX_STANDARD          23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS        OFF)

set(CMAKE_ASM_COMPILER clang)
set(CMAKE_C_COMPILER   clang)

option(BUILD_UNIT_TESTS         "Build unit tests"        OFF)
option(BUILD_INTEGRATION_TESTS  "Build integration tests" OFF)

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
