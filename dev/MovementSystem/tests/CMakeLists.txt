set(MOVEMENT_SYSTEM_TEST_NAME_LIST
    try_move
)

foreach (TEST_NAME ${MOVEMENT_SYSTEM_TEST_NAME_LIST})
    add_subdirectory(${TEST_NAME})
endforeach()
