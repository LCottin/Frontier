add_executable(unit_test_survivor_get_inventory
    Survivor_get_inventory_test.cpp
)

target_link_libraries(unit_test_survivor_get_inventory
    PRIVATE
        GTest::gtest_main
        Survivor
)

include(GoogleTest)
gtest_discover_tests(
    unit_test_survivor_get_inventory
    NO_PRETTY_VALUES
    TEST_PREFIX "Unit."
    PROPERTIES LABELS "unit"
)
