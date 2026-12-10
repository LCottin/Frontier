add_executable(integration_test_command_system_gather_resources
    CommandSystem_gather_resources_test.cpp
)

target_link_libraries(integration_test_command_system_gather_resources
    PRIVATE
        GTest::gtest_main
        CommandSystem
)

include(GoogleTest)
gtest_discover_tests(
    integration_test_command_system_gather_resources
    NO_PRETTY_VALUES
    TEST_PREFIX "Integration."
    PROPERTIES LABELS "integration"
)
