add_executable(integration_test_simulation_move_invalid_position
    Simulation_move_invalid_position_test.cpp
)

target_link_libraries(integration_test_simulation_move_invalid_position
    PRIVATE GTest::gtest_main Simulation
)

include(GoogleTest)
gtest_discover_tests(
    integration_test_simulation_move_invalid_position
    NO_PRETTY_VALUES
    TEST_PREFIX "Integration."
    PROPERTIES LABELS "integration"
)
