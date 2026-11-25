add_executable(unit_test_resource_system_try_drop
    ResourceSystem_try_drop_test.cpp
)

target_link_libraries(unit_test_resource_system_try_drop
    PRIVATE
        GTest::gtest_main
        ResourceSystem
)

include(GoogleTest)
gtest_discover_tests(
    unit_test_resource_system_try_drop
    NO_PRETTY_VALUES
    TEST_PREFIX "Unit."
    PROPERTIES LABELS "unit"
)
