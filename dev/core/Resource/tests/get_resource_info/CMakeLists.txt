add_executable(unit_test_resource_get_resource_info
    Resource_get_resource_info_test.cpp
)

target_link_libraries(unit_test_resource_get_resource_info
    PRIVATE
        GTest::gtest_main
        Resource
)

include(GoogleTest)
gtest_discover_tests(
    unit_test_resource_get_resource_info
    NO_PRETTY_VALUES
    TEST_PREFIX "Unit."
    PROPERTIES LABELS "unit"
)
