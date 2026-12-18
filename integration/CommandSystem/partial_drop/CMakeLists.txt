add_executable(integration_test_command_system_partial_drop
    CommandSystem_partial_drop_test.cpp
)

target_link_libraries(integration_test_command_system_partial_drop
    PRIVATE
        GTest::gtest_main
        CommandSystem
)

include(GoogleTest)
gtest_discover_tests(
    integration_test_command_system_partial_drop
    NO_PRETTY_VALUES
    TEST_PREFIX "Integration."
    PROPERTIES LABELS "integration"
)
