add_subdirectory(Simulation)
add_subdirectory(Time)

add_executable(frontier
    main.cpp
)
target_link_libraries(frontier
    Simulation
    Time
)
