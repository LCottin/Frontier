set (INTEGRATION_TEST_NAME_LIST
    simulation
)

foreach (TEST_NAME ${INTEGRATION_TEST_NAME_LIST})
    add_subdirectory(${TEST_NAME})
endforeach()
