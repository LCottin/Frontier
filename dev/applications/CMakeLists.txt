add_executable(frontier
    main.cpp
)

target_link_libraries(frontier
    Simulation
    TerminalRenderer
    MovementSystem
)
