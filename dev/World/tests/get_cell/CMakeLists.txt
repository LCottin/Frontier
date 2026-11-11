add_executable(unit_test_world_get_cell
    World_get_cell_test.cpp
)

target_link_libraries(unit_test_world_get_cell
    PRIVATE
        GTest::gtest_main
        World)

include(GoogleTest)
gtest_discover_tests(
    unit_test_world_get_cell
    NO_PRETTY_VALUES
    TEST_PREFIX "Unit."
    PROPERTIES LABELS "unit"
)
