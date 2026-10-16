
cmake_minimum_required(VERSION 3.25)

set(CMAKE_CXX_STANDARD 26)

set(CMAKE_ASM_COMPILER clang)
set(CMAKE_C_COMPILER   clang)


project(Frontier
    LANGUAGES CXX
    VERSION 0.1.0
)
    set(BIN_DIR                         ${CMAKE_BINARY_DIR}/bin)
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY  ${BIN_DIR})

    add_subdirectory(dev)
