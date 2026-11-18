add_executable(unit_test_on_survivor_created
    NeedsSystem_on_survivor_created_test.cpp
)

target_link_libraries(unit_test_on_survivor_created
    PRIVATE
        GTest::gtest_main
        NeedsSystem
)

include(GoogleTest)
gtest_discover_tests(
    unit_test_on_survivor_created
    NO_PRETTY_VALUES
    TEST_PREFIX "Unit."
    PROPERTIES LABELS "unit"
)
