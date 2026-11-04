add_subdirectory(Simulation)
add_subdirectory(Time)
add_subdirectory(Terrain)
add_subdirectory(World)
add_subdirectory(TerminalRenderer)
add_subdirectory(Survivor)
add_subdirectory(NeedsSystem)
add_subdirectory(MovementSystem)

add_executable(frontier
    main.cpp
)

target_link_libraries(frontier
    Simulation
    Time
    Terrain
    World
    TerminalRenderer
    Survivor
)
