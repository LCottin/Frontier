add_executable(integration_test_simulation_update
    Simulation_update_test.cpp
)

target_link_libraries(integration_test_simulation_update
    PRIVATE
        GTest::gtest_main
        Simulation
)

include(GoogleTest)
gtest_discover_tests(
    integration_test_simulation_update
    NO_PRETTY_VALUES
    TEST_PREFIX "Integration."
    PROPERTIES LABELS "integration"
)
