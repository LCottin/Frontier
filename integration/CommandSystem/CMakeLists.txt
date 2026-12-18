set(COMMAND_SYSTEM_TEST_NAME_LIST
    gather_resources
    gather_empty_cell
    partial_drop
    unknown_gather_survivor
    unknown_drop_survivor
)

foreach (TEST_NAME ${COMMAND_SYSTEM_TEST_NAME_LIST})
    add_subdirectory(${TEST_NAME})
endforeach()
