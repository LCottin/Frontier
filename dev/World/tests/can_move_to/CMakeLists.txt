add_executable(unit_test_world_can_move_to
    World_can_move_to_test.cpp
)

target_link_libraries(unit_test_world_can_move_to
    PRIVATE
        GTest::gtest_main
        World
)

include(GoogleTest)
gtest_discover_tests(
    unit_test_world_can_move_to
    NO_PRETTY_VALUES
    TEST_PREFIX "Unit."
    PROPERTIES LABELS "unit"
)
