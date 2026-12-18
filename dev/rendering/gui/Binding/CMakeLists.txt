set(CMP_NAME "Binding")
set(CMP_PATH ${CMAKE_CURRENT_SOURCE_DIR})

# Source files of the library
set(CMP_SRC
    ${CMP_PATH}/src/Binding_entry.cpp
)

# Include directories of the library
set(CMP_INC
    ${CMP_PATH}/inc
)

# Binding helpers are header-only and are also used by SimulationController.
add_library(BindingHeaders INTERFACE)
target_include_directories(BindingHeaders
    INTERFACE
        ${CMP_INC}
)
target_link_libraries(BindingHeaders
    INTERFACE
        CommandSystem
        ResourceSystem
        godot::cpp
)

# Create the Godot extension target
add_library(${CMP_NAME}
    SHARED
        ${CMP_SRC}
)

target_link_libraries(${CMP_NAME}
    PRIVATE
        SimulationController
        godot::cpp
)

# Build library for godot
set_target_properties(${CMP_NAME} PROPERTIES
    OUTPUT_NAME "${CMP_NAME}_${FRONTIER_PLATFORM}"
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/"
)

# Copy the library into the Godot project (res://bin/<debug|release>/) so the
# editor finds it and exports include it, whatever the build directory is
set(GODOT_PROJECT_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../godot)
add_custom_command(TARGET ${CMP_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory
        "${GODOT_PROJECT_DIR}/bin/$<IF:$<CONFIG:Release>,release,debug>"
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "$<TARGET_FILE:${CMP_NAME}>"
        "${GODOT_PROJECT_DIR}/bin/$<IF:$<CONFIG:Release>,release,debug>/"
    COMMENT "Copying ${CMP_NAME} into the Godot project"
)
