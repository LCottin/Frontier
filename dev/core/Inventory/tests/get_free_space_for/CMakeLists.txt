add_executable(unit_test_inventory_get_free_space_for
    Inventory_get_free_space_for_test.cpp
)

target_link_libraries(unit_test_inventory_get_free_space_for
    PRIVATE
        GTest::gtest_main
        Inventory
)

include(GoogleTest)
gtest_discover_tests(
    unit_test_inventory_get_free_space_for
    NO_PRETTY_VALUES
    TEST_PREFIX "Unit."
    PROPERTIES LABELS "unit"
)
