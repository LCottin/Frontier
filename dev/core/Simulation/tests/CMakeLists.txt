set(SIMULATION_TEST_NAME_LIST
    constructor
    get_snapshot
    move_intent
    try_move_survivor
)

foreach (TEST_NAME ${SIMULATION_TEST_NAME_LIST})
    add_subdirectory(${TEST_NAME})
endforeach()
