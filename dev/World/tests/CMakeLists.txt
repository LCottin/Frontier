set(WORLD_TEST_NAME_LIST
    construction_error
    construction_nominal
    generate
    get_height
    get_seed
    get_width
)

foreach (TEST_NAME ${WORLD_TEST_NAME_LIST})
    add_subdirectory(${TEST_NAME})
endforeach()
