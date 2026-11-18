add_executable(unit_test_construction_error
    World_construction_error_test.cpp
)

target_link_libraries(unit_test_construction_error
    PRIVATE
        GTest::gtest_main
        World
)

include(GoogleTest)
gtest_discover_tests(
    unit_test_construction_error
    NO_PRETTY_VALUES
    TEST_PREFIX "Unit."
    PROPERTIES LABELS "unit"
)
