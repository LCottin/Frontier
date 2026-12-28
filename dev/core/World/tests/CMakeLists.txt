set(WORLD_TEST_NAME_LIST
    can_move_to
    construction_error
    construction_nominal
    find_spawn_cell
    generate
    generate_resources
    get_cell
    get_height
    get_seed
    get_terrain_info
    get_width
)

foreach (TEST_NAME ${WORLD_TEST_NAME_LIST})
    add_subdirectory(${TEST_NAME})
endforeach()
