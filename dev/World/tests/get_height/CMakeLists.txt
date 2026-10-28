add_executable(unit_test_get_height
    World_get_height_test.cpp
)

target_link_libraries(unit_test_get_height
    PRIVATE
        GTest::gtest_main
        World
)

include(GoogleTest)
gtest_discover_tests(
    unit_test_get_height
    NO_PRETTY_VALUES
    TEST_PREFIX "Unit."
    PROPERTIES LABELS "unit"
)
