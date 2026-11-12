add_executable(unit_test_on_survivor_removed
    NeedsSystem_on_survivor_removed_test.cpp
)

target_link_libraries(unit_test_on_survivor_removed
    PRIVATE
        GTest::gtest_main
        NeedsSystem
)

include(GoogleTest)
gtest_discover_tests(
    unit_test_on_survivor_removed
    NO_PRETTY_VALUES
    TEST_PREFIX "Unit."
    PROPERTIES LABELS "unit"
)
