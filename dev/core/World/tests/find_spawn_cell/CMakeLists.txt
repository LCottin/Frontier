add_executable(unit_test_find_spawn_cell
    World_find_spawn_cell_test.cpp
)

target_link_libraries(unit_test_find_spawn_cell
    PRIVATE
        GTest::gtest_main
        World
)

include(GoogleTest)
gtest_discover_tests(
    unit_test_find_spawn_cell
    NO_PRETTY_VALUES
    TEST_PREFIX "Unit."
    PROPERTIES LABELS "unit"
)
