set(CMP_NAME "Simulation")
set(CMP_PATH ${CMAKE_CURRENT_SOURCE_DIR})

# Source files of the library
set(CMP_SRC
    ${CMP_PATH}/src/Simulation_apply_move_intents.cpp
    ${CMP_PATH}/src/Simulation_clear_move_intent.cpp
    ${CMP_PATH}/src/Simulation_find_survivor_by_id.cpp
    ${CMP_PATH}/src/Simulation_get_snapshot.cpp
    ${CMP_PATH}/src/Simulation_get_survivor_inventory.cpp
    ${CMP_PATH}/src/Simulation_get_survivor_tile_resources.cpp
    ${CMP_PATH}/src/Simulation_get_survivors.cpp
    ${CMP_PATH}/src/Simulation_get_world.cpp
    ${CMP_PATH}/src/Simulation_remove_dead_survivors.cpp
    ${CMP_PATH}/src/Simulation_set_move_intent.cpp
    ${CMP_PATH}/src/Simulation_try_drop_resource.cpp
    ${CMP_PATH}/src/Simulation_try_gather_resource.cpp
    ${CMP_PATH}/src/Simulation_try_move_survivor.cpp
    ${CMP_PATH}/src/Simulation_update.cpp
    ${CMP_PATH}/src/Simulation.cpp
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

# Link libraries for the library target
target_link_libraries(${CMP_NAME}
    PUBLIC
        Time
        World
        Survivor
        NeedsSystem
        MovementSystem
        ResourceSystem
)

if (BUILD_UNIT_TESTS)
    add_subdirectory(tests)
endif()
