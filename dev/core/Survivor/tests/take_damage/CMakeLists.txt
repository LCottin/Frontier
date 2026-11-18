add_executable(unit_test_survivor_take_damage
    Survivor_take_damage_test.cpp
)

target_link_libraries(unit_test_survivor_take_damage
    PRIVATE
        GTest::gtest_main
        Survivor
)

include(GoogleTest)
gtest_discover_tests(
    unit_test_survivor_take_damage
    NO_PRETTY_VALUES
    TEST_PREFIX "Unit."
    PROPERTIES LABELS "unit"
)
