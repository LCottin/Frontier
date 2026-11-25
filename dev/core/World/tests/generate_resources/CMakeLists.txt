add_executable(unit_test_world_generate_resources
    World_generate_resources_test.cpp
)

target_link_libraries(unit_test_world_generate_resources
    PRIVATE
        GTest::gtest_main
        World
)

include(GoogleTest)
gtest_discover_tests(
    unit_test_world_generate_resources
    NO_PRETTY_VALUES
    TEST_PREFIX "Unit."
    PROPERTIES LABELS "unit"
)
