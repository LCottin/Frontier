set(SURVIVOR_TEST_NAME_LIST
    display_info
    get_health
    get_id
    get_inventory
    get_position
    get_snapshot
    get_satiety
    is_alive
    move_to
    reduce_satiety
    take_damage
)

foreach (TEST_NAME ${SURVIVOR_TEST_NAME_LIST})
    add_subdirectory(${TEST_NAME})
endforeach()
