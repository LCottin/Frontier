set(SIMULATION_TEST_NAME_LIST
    determinism
    move_invalid_direction
    remove_dead
    update_needs
)

foreach (TEST_NAME ${SIMULATION_TEST_NAME_LIST})
    add_subdirectory(${TEST_NAME})
endforeach()
