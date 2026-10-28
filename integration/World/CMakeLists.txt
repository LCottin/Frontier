set(WORLD_TEST_NAME_LIST
    same_cells
)

foreach (TEST_NAME ${WORLD_TEST_NAME_LIST})
    add_subdirectory(${TEST_NAME})
endforeach()
