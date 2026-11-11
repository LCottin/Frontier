add_executable(integration_test_simulation_remove_dead
    Simulation_remove_dead_test.cpp
)

target_link_libraries(integration_test_simulation_remove_dead
    PRIVATE GTest::gtest_main Simulation
)

include(GoogleTest)
gtest_discover_tests(
    integration_test_simulation_remove_dead
    NO_PRETTY_VALUES
    TEST_PREFIX "Integration."
    PROPERTIES LABELS "integration"
)
