#ifndef __SIMULATION_HPP__
#define __SIMULATION_HPP__

#include "Time.hpp"
#include "World.hpp"

class Simulation
{
    public:
        explicit Simulation(const seed_t seed = 0);
        void update(void);

    private:
        Time  _time;
        World _world;
};

#endif /* __SIMULATION_HPP__ */
