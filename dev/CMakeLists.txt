add_subdirectory(Simulation)
add_subdirectory(Time)
add_subdirectory(Terrain)

add_executable(frontier
    main.cpp
)
target_link_libraries(frontier
    Simulation
    Time
    Terrain
)
