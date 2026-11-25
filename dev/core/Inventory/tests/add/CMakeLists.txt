add_executable(unit_test_inventory_add
    Inventory_add_test.cpp
)

target_link_libraries(unit_test_inventory_add
    PRIVATE
        GTest::gtest_main
        Inventory
)

include(GoogleTest)
gtest_discover_tests(
    unit_test_inventory_add
    NO_PRETTY_VALUES
    TEST_PREFIX "Unit."
    PROPERTIES LABELS "unit"
)
