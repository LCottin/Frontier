set(RESOURCE_SYSTEM_TEST_NAME_LIST
    try_drop
    try_gather
)

foreach (TEST_NAME ${RESOURCE_SYSTEM_TEST_NAME_LIST})
    add_subdirectory(${TEST_NAME})
endforeach()
