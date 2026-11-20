add_executable(unit_test_simulation_get_snapshot
    Simulation_get_snapshot_test.cpp
)

target_link_libraries(unit_test_simulation_get_snapshot
    PRIVATE
        GTest::gtest_main
        Simulation
)

include(GoogleTest)
gtest_discover_tests(
    unit_test_simulation_get_snapshot
    NO_PRETTY_VALUES
    TEST_PREFIX "Unit."
    PROPERTIES LABELS "unit"
)
