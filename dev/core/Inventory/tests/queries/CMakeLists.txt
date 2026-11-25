add_executable(unit_test_inventory_queries
    Inventory_queries_test.cpp
)

target_link_libraries(unit_test_inventory_queries
    PRIVATE
        GTest::gtest_main
        Inventory
)

include(GoogleTest)
gtest_discover_tests(
    unit_test_inventory_queries
    NO_PRETTY_VALUES
    TEST_PREFIX "Unit."
    PROPERTIES LABELS "unit"
)
