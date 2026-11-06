add_executable(integration_test_simulation_move_invalid_direction
    Simulation_move_invalid_direction_test.cpp
)

target_link_libraries(integration_test_simulation_move_invalid_direction
    PRIVATE GTest::gtest_main Simulation
)

include(GoogleTest)
gtest_discover_tests(
    integration_test_simulation_move_invalid_direction
    NO_PRETTY_VALUES
    TEST_PREFIX "Integration."
    PROPERTIES LABELS "integration"
)
