add_executable(unit_test_get_seed
    World_get_seed_test.cpp
)

target_link_libraries(unit_test_get_seed
    PRIVATE
        GTest::gtest_main
        World
)

include(GoogleTest)
gtest_discover_tests(
    unit_test_get_seed
    NO_PRETTY_VALUES
    TEST_PREFIX "Unit."
    PROPERTIES LABELS "unit"
)
