add_executable(unit_test_cell_add_resource
    Cell_add_resource_test.cpp
)

target_link_libraries(unit_test_cell_add_resource
    PRIVATE
        GTest::gtest_main
        Cell
)

include(GoogleTest)
gtest_discover_tests(
    unit_test_cell_add_resource
    NO_PRETTY_VALUES
    TEST_PREFIX "Unit."
    PROPERTIES LABELS "unit"
)
