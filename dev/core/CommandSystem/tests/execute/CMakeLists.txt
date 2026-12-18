add_executable(unit_test_command_system_execute
    CommandSystem_execute_test.cpp
)

target_link_libraries(unit_test_command_system_execute
    PRIVATE
        GTest::gtest_main
        CommandSystem
)

include(GoogleTest)
gtest_discover_tests(
    unit_test_command_system_execute
    NO_PRETTY_VALUES
    TEST_PREFIX "Unit."
    PROPERTIES LABELS "unit"
)
