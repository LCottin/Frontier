set(CELL_TEST_NAME_LIST
    add_resource
    construction
    take_resource
)

foreach (TEST_NAME ${CELL_TEST_NAME_LIST})
    add_subdirectory(${TEST_NAME})
endforeach()
