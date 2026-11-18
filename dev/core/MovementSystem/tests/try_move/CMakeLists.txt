add_executable(unit_test_movement_system_try_move
    MovementSystem_try_move_test.cpp
)

target_link_libraries(unit_test_movement_system_try_move
    PRIVATE
        GTest::gtest_main
        MovementSystem
)

include(GoogleTest)
gtest_discover_tests(
    unit_test_movement_system_try_move
    NO_PRETTY_VALUES
    TEST_PREFIX "Unit."
    PROPERTIES LABELS "unit"
)
