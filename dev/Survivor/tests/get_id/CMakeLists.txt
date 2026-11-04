add_executable(unit_test_survivor_get_id
    Survivor_get_id_test.cpp
)

target_link_libraries(unit_test_survivor_get_id
    PRIVATE
        GTest::gtest_main
        Survivor
)

include(GoogleTest)
gtest_discover_tests(
    unit_test_survivor_get_id
    NO_PRETTY_VALUES
    TEST_PREFIX "Unit."
    PROPERTIES LABELS "unit"
)
