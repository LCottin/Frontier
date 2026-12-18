add_executable(integration_test_command_system_unknown_gather_survivor
    CommandSystem_unknown_gather_survivor_test.cpp
)

target_link_libraries(integration_test_command_system_unknown_gather_survivor
    PRIVATE
        GTest::gtest_main
        CommandSystem
)

include(GoogleTest)
gtest_discover_tests(
    integration_test_command_system_unknown_gather_survivor
    NO_PRETTY_VALUES
    TEST_PREFIX "Integration."
    PROPERTIES LABELS "integration"
)
