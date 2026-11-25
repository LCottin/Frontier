add_executable(unit_test_resource_system_try_gather
    ResourceSystem_try_gather_test.cpp
)

target_link_libraries(unit_test_resource_system_try_gather
    PRIVATE
        GTest::gtest_main
        ResourceSystem
)

include(GoogleTest)
gtest_discover_tests(
    unit_test_resource_system_try_gather
    NO_PRETTY_VALUES
    TEST_PREFIX "Unit."
    PROPERTIES LABELS "unit"
)
