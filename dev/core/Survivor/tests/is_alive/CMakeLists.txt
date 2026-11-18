add_executable(unit_test_survivor_is_alive
    Survivor_is_alive_test.cpp
)

target_link_libraries(unit_test_survivor_is_alive
    PRIVATE
        GTest::gtest_main
        Survivor
)

include(GoogleTest)
gtest_discover_tests(
    unit_test_survivor_is_alive
    NO_PRETTY_VALUES
    TEST_PREFIX "Unit."
    PROPERTIES LABELS "unit"
)
