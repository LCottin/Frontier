set(CMP_NAME "Survivor")
set(CMP_PATH ${CMAKE_CURRENT_SOURCE_DIR})

# Source files of the library
set(CMP_SRC
    ${CMP_PATH}/src/Survivor_display_info.cpp
    ${CMP_PATH}/src/Survivor_get_health.cpp
    ${CMP_PATH}/src/Survivor_get_id.cpp
    ${CMP_PATH}/src/Survivor_get_inventory.cpp
    ${CMP_PATH}/src/Survivor_get_position.cpp
    ${CMP_PATH}/src/Survivor_get_precise_position.cpp
    ${CMP_PATH}/src/Survivor_get_satiety.cpp
    ${CMP_PATH}/src/Survivor_get_snapshot.cpp
    ${CMP_PATH}/src/Survivor_is_alive.cpp
    ${CMP_PATH}/src/Survivor_move_to_precise.cpp
    ${CMP_PATH}/src/Survivor_move_to.cpp
    ${CMP_PATH}/src/Survivor_reduce_satiety.cpp
    ${CMP_PATH}/src/Survivor_take_damage.cpp
    ${CMP_PATH}/src/Survivor_to_precise.cpp
    ${CMP_PATH}/src/Survivor.cpp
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
        Inventory
)

if (BUILD_UNIT_TESTS)
    add_subdirectory(tests)
endif()
