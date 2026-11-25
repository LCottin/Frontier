set(CMP_NAME "TerminalRenderer")
set(CMP_PATH ${CMAKE_CURRENT_SOURCE_DIR})

# Source files of the library
set(CMP_SRC
    ${CMP_PATH}/src/TerminalRenderer_ground_line.cpp
    ${CMP_PATH}/src/TerminalRenderer_inventory_line.cpp
    ${CMP_PATH}/src/TerminalRenderer_map.cpp
    ${CMP_PATH}/src/TerminalRenderer_render.cpp
)

# Include directories of the library
set(CMP_INC
    ${CMP_PATH}/inc
)

# Create the library target
add_library(${CMP_NAME}
    STATIC
        ${CMP_SRC}
)

# Specify include directories for the library target
target_include_directories(${CMP_NAME}
    PUBLIC
        ${CMP_INC}
)

# Link with libraries if needed
target_link_libraries(${CMP_NAME}
    PUBLIC
        Simulation
)

if (BUILD_UNIT_TESTS)
    add_subdirectory(tests)
endif()
