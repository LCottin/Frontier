add_executable(unit_test_survivor_get_position
    Survivor_get_position_test.cpp
)

target_link_libraries(unit_test_survivor_get_position
    PRIVATE
        GTest::gtest_main
        Survivor
        World
)

include(GoogleTest)
gtest_discover_tests(
    unit_test_survivor_get_position
    NO_PRETTY_VALUES
    TEST_PREFIX "Unit."
    PROPERTIES LABELS "unit"
)
