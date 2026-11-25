set(SIMULATION_TEST_NAME_LIST
    determinism
    gather_and_drop
    move_invalid_direction
    move_invalid_position
    remove_dead
    update_needs
)

foreach (TEST_NAME ${SIMULATION_TEST_NAME_LIST})
    add_subdirectory(${TEST_NAME})
endforeach()
