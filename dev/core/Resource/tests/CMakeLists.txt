set(RESOURCE_TEST_NAME_LIST
    get_resource_info
)

foreach (TEST_NAME ${RESOURCE_TEST_NAME_LIST})
    add_subdirectory(${TEST_NAME})
endforeach()
