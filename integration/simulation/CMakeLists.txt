set (SIMULATION_TEST_NAME_LIST
    update
)

foreach (TEST_NAME ${SIMULATION_TEST_NAME_LIST})
    add_subdirectory(${TEST_NAME})
endforeach()
