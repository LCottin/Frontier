add_executable(unit_test_update
    NeedsSystem_update_test.cpp
)

target_link_libraries(unit_test_update
    PRIVATE
        GTest::gtest_main
        NeedsSystem
)

include(GoogleTest)
gtest_discover_tests(
    unit_test_update
    NO_PRETTY_VALUES
    TEST_PREFIX "Unit."
    PROPERTIES LABELS "unit"
)
