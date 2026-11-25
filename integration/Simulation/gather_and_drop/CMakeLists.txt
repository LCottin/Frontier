add_executable(integration_test_simulation_gather_and_drop
    Simulation_gather_and_drop_test.cpp
)

target_link_libraries(integration_test_simulation_gather_and_drop
    PRIVATE
        GTest::gtest_main
        Simulation
)

include(GoogleTest)
gtest_discover_tests(
    integration_test_simulation_gather_and_drop
    NO_PRETTY_VALUES
    TEST_PREFIX "Integration."
    PROPERTIES LABELS "integration"
)
