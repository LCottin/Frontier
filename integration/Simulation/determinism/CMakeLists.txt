add_executable(integration_test_simulation_determinism
    Simulation_determinism_test.cpp
)

target_link_libraries(integration_test_simulation_determinism
    PRIVATE GTest::gtest_main Simulation
)

include(GoogleTest)
gtest_discover_tests(
    integration_test_simulation_determinism
    NO_PRETTY_VALUES
    TEST_PREFIX "Integration."
    PROPERTIES LABELS "integration"
)
