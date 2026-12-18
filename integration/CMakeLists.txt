set(INTEGRATION_TEST_NAME_LIST
    CommandSystem
    Simulation
    World
)

foreach (TEST_NAME ${INTEGRATION_TEST_NAME_LIST})
    add_subdirectory(${TEST_NAME})
endforeach()
