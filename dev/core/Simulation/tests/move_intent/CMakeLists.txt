add_executable(unit_test_simulation_move_intent
    Simulation_move_intent_test.cpp
)

target_link_libraries(unit_test_simulation_move_intent
    PRIVATE
        GTest::gtest_main
        Simulation
)

include(GoogleTest)
gtest_discover_tests(
    unit_test_simulation_move_intent
    NO_PRETTY_VALUES
    TEST_PREFIX "Unit."
    PROPERTIES LABELS "unit"
)
