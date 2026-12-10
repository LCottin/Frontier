add_executable(unit_test_command_system_get_status_name
    CommandSystem_get_status_name_test.cpp
)

target_link_libraries(unit_test_command_system_get_status_name
    PRIVATE
        GTest::gtest_main
        CommandSystem
)

include(GoogleTest)
gtest_discover_tests(
    unit_test_command_system_get_status_name
    NO_PRETTY_VALUES
    TEST_PREFIX "Unit."
    PROPERTIES LABELS "unit"
)
