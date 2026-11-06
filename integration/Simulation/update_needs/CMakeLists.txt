add_executable(integration_test_simulation_update_needs
    Simulation_update_needs_test.cpp
)

target_link_libraries(integration_test_simulation_update_needs
    PRIVATE GTest::gtest_main Simulation
)

include(GoogleTest)
gtest_discover_tests(
    integration_test_simulation_update_needs
    NO_PRETTY_VALUES
    TEST_PREFIX "Integration."
    PROPERTIES LABELS "integration"
)
