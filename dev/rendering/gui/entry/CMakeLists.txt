set(CMP_NAME "entry")
set(CMP_PATH ${CMAKE_CURRENT_SOURCE_DIR})

# Source files of the library
set(CMP_SRC
    ${CMP_PATH}/src/entry.cpp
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
    PRIVATE
        ${CMP_INC}
)

# Link with libraries if needed
target_link_libraries(${CMP_NAME}
    PRIVATE
        SimulationController
        godot::cpp
)

# Build library for godot
set_target_properties(${CMP_NAME} PROPERTIES
    OUTPUT_NAME "${CMP_NAME}_${FRONTIER_PLATFORM}"
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/client/godot/bin"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/client/godot/bin"
)
