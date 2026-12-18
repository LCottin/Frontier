add_executable(unit_test_command_system_apply
    CommandSystem_apply_test.cpp
)

target_link_libraries(unit_test_command_system_apply
    PRIVATE
        GTest::gtest_main
        CommandSystem
)

include(GoogleTest)
gtest_discover_tests(
    unit_test_command_system_apply
    NO_PRETTY_VALUES
    TEST_PREFIX "Unit."
    PROPERTIES LABELS "unit"
)
