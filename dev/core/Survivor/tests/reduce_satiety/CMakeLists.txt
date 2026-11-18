add_executable(unit_test_survivor_reduce_satiety
    Survivor_reduce_satiety_test.cpp
)

target_link_libraries(unit_test_survivor_reduce_satiety
    PRIVATE
        GTest::gtest_main
        Survivor
)

include(GoogleTest)
gtest_discover_tests(
    unit_test_survivor_reduce_satiety
    NO_PRETTY_VALUES
    TEST_PREFIX "Unit."
    PROPERTIES LABELS "unit"
)
