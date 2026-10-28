add_executable(integration_test_world_same_cells
    World_same_cells.cpp
)

target_link_libraries(integration_test_world_same_cells
    PRIVATE
        GTest::gtest_main
        World
)

include(GoogleTest)
gtest_discover_tests(
    integration_test_world_same_cells
    NO_PRETTY_VALUES
    TEST_PREFIX "Integration."
    PROPERTIES LABELS "integration"
)
