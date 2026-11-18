add_executable(unit_test_generate
    World_generate_test.cpp
)

target_link_libraries(unit_test_generate
    PRIVATE
        GTest::gtest_main
        World
)

include(GoogleTest)
gtest_discover_tests(
    unit_test_generate
    NO_PRETTY_VALUES
    TEST_PREFIX "Unit."
    PROPERTIES LABELS "unit"
)
