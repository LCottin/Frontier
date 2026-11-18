add_executable(unit_test_survivor_move_to
    Survivor_move_to_test.cpp
)

target_link_libraries(unit_test_survivor_move_to
    PRIVATE
        GTest::gtest_main
        Survivor
        World
)

include(GoogleTest)
gtest_discover_tests(
    unit_test_survivor_move_to
    NO_PRETTY_VALUES
    TEST_PREFIX "Unit."
    PROPERTIES LABELS "unit"
)
