add_executable(unit_test_world_get_terrain_info
    World_get_terrain_info_test.cpp
)

target_link_libraries(unit_test_world_get_terrain_info
    PRIVATE
        GTest::gtest_main
        Terrain)

include(GoogleTest)
gtest_discover_tests(
    unit_test_world_get_terrain_info
    NO_PRETTY_VALUES
    TEST_PREFIX "Unit."
    PROPERTIES LABELS "unit"
)
