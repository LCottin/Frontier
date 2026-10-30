set(TERMINAL_RENDERER_TEST_NAME_LIST
    render
)

foreach (TEST_NAME ${TERMINAL_RENDERER_TEST_NAME_LIST})
    add_subdirectory(${TEST_NAME})
endforeach()
