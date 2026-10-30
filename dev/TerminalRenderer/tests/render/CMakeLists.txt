add_executable(unit_test_terminalrenderer_render
    TerminalRenderer_render_test.cpp
)

target_link_libraries(unit_test_terminalrenderer_render
    PRIVATE
        GTest::gtest_main
        TerminalRenderer
)

include(GoogleTest)
gtest_discover_tests(
    unit_test_terminalrenderer_render
    NO_PRETTY_VALUES
    TEST_PREFIX "Unit."
    PROPERTIES LABELS "unit"
)
