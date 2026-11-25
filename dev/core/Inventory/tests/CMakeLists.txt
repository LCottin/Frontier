set(INVENTORY_TEST_NAME_LIST
    add
    get_free_space_for
    queries
    remove
)

foreach (TEST_NAME ${INVENTORY_TEST_NAME_LIST})
    add_subdirectory(${TEST_NAME})
endforeach()
