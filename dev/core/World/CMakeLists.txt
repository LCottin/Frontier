set(CMP_NAME "World")
set(CMP_PATH ${CMAKE_CURRENT_SOURCE_DIR})

# Source files of the library
set(CMP_SRC
    ${CMP_PATH}/src/World_can_move_to.cpp
    ${CMP_PATH}/src/World_generate.cpp
    ${CMP_PATH}/src/World_get_cell.cpp
    ${CMP_PATH}/src/World_get_width.cpp
    ${CMP_PATH}/src/World_get_height.cpp
    ${CMP_PATH}/src/World_get_seed.cpp
    ${CMP_PATH}/src/World_find_spawn_cell.cpp
    ${CMP_PATH}/src/World_find_nearest_cell.cpp
    ${CMP_PATH}/src/World_is_cell_walkable.cpp
    ${CMP_PATH}/src/World_is_position_inside.cpp
    ${CMP_PATH}/src/World.cpp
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
        Cell
        Terrain
        Survivor
)

if (BUILD_UNIT_TESTS)
    add_subdirectory(tests)
endif()
