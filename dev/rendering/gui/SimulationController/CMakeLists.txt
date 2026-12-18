set(CMP_NAME "SimulationController")
set(CMP_PATH ${CMAKE_CURRENT_SOURCE_DIR})

# Source files of the library
set(CMP_SRC
    ${CMP_PATH}/src/SimulationController_bind_methods.cpp
    ${CMP_PATH}/src/SimulationController_drop_resource.cpp
    ${CMP_PATH}/src/SimulationController_execute_transfer.cpp
    ${CMP_PATH}/src/SimulationController_gather_resource.cpp
    ${CMP_PATH}/src/SimulationController_get_snapshot.cpp
    ${CMP_PATH}/src/SimulationController_get_survivor_inventory.cpp
    ${CMP_PATH}/src/SimulationController_get_survivor_tile_resources.cpp
    ${CMP_PATH}/src/SimulationController_get_terrain_map.cpp
    ${CMP_PATH}/src/SimulationController_get_terrain_names.cpp
    ${CMP_PATH}/src/SimulationController_get_world_configuration.cpp
    ${CMP_PATH}/src/SimulationController_move_survivor_down.cpp
    ${CMP_PATH}/src/SimulationController_move_survivor_left.cpp
    ${CMP_PATH}/src/SimulationController_move_survivor_right.cpp
    ${CMP_PATH}/src/SimulationController_move_survivor_up.cpp
    ${CMP_PATH}/src/SimulationController_start_move_survivor.cpp
    ${CMP_PATH}/src/SimulationController_stop_move_survivor.cpp
    ${CMP_PATH}/src/SimulationController_update.cpp
    ${CMP_PATH}/src/SimulationController_value_to_direction.cpp
    ${CMP_PATH}/src/SimulationController_value_to_survivor_id.cpp
    ${CMP_PATH}/src/SimulationController.cpp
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
        World
        Survivor
        CommandSystem
        Resource
        BindingHeaders
        godot::cpp
)
