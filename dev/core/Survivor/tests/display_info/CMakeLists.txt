add_executable(unit_test_survivor_display_info
    Survivor_display_info_test.cpp
)

target_link_libraries(unit_test_survivor_display_info
    PRIVATE
        GTest::gtest_main
        Survivor
        World
)

include(GoogleTest)
gtest_discover_tests(
    unit_test_survivor_display_info
    NO_PRETTY_VALUES
    TEST_PREFIX "Unit."
    PROPERTIES LABELS "unit"
)
