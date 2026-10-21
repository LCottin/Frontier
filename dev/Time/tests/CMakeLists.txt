set (TIME_TEST_NAME_LIST
    update
)

foreach (TEST_NAME ${TIME_TEST_NAME_LIST})
    add_subdirectory(${TEST_NAME})
endforeach()
