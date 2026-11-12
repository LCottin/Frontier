add_executable(unit_test_simulation_try_move_survivor
    Simulation_try_move_survivor_test.cpp
)

target_link_libraries(unit_test_simulation_try_move_survivor
    PRIVATE
        GTest::gtest_main
        Simulation
)

include(GoogleTest)
gtest_discover_tests(
    unit_test_simulation_try_move_survivor
    NO_PRETTY_VALUES
    TEST_PREFIX "Unit."
    PROPERTIES LABELS "unit"
)
