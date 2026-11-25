add_executable(unit_test_cell_construction
    Cell_construction_test.cpp
)

target_link_libraries(unit_test_cell_construction
    PRIVATE
        GTest::gtest_main
        Cell
)

include(GoogleTest)
gtest_discover_tests(
    unit_test_cell_construction
    NO_PRETTY_VALUES
    TEST_PREFIX "Unit."
    PROPERTIES LABELS "unit"
)
