add_executable(unit_test_survivor_get_health
    Survivor_get_health_test.cpp
)

target_link_libraries(unit_test_survivor_get_health
    PRIVATE
        GTest::gtest_main
        Survivor
)

include(GoogleTest)
gtest_discover_tests(
    unit_test_survivor_get_health
    NO_PRETTY_VALUES
    TEST_PREFIX "Unit."
    PROPERTIES LABELS "unit"
)
