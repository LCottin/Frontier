add_executable(unit_test_construction_nominal
    World_construction_nominal_test.cpp
)

target_link_libraries(unit_test_construction_nominal
    PRIVATE
        GTest::gtest_main
        World
)

include(GoogleTest)
gtest_discover_tests(
    unit_test_construction_nominal
    NO_PRETTY_VALUES
    TEST_PREFIX "Unit."
    PROPERTIES LABELS "unit"
)
