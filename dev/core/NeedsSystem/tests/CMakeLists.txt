set(NEEDS_SYSTEM_TEST_NAME_LIST
    on_survivor_created
    on_survivor_removed
    update
)

foreach (TEST_NAME ${NEEDS_SYSTEM_TEST_NAME_LIST})
    add_subdirectory(${TEST_NAME})
endforeach()
