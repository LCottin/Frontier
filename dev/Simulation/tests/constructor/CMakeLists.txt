add_executable(unit_test_simulation_construction
    Simulation_construction_test.cpp
)

target_link_libraries(unit_test_simulation_construction
    PRIVATE
        GTest::gtest_main
        Simulation
)

include(GoogleTest)
gtest_discover_tests(
    unit_test_simulation_construction
    NO_PRETTY_VALUES
    TEST_PREFIX "Unit."
    PROPERTIES LABELS "unit"
)
