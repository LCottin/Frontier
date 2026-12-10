set(COMMAND_SYSTEM_TEST_NAME_LIST
    apply
    execute
    get_status_name
)

foreach (TEST_NAME ${COMMAND_SYSTEM_TEST_NAME_LIST})
    add_subdirectory(${TEST_NAME})
endforeach()
