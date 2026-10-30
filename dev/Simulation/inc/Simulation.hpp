#ifndef __SIMULATION_HPP__
#define __SIMULATION_HPP__

#include "Time.hpp"
#include "World.hpp"

class Simulation
{
    public:
        explicit Simulation(
                    const std::size_t width  = 800,
                    const std::size_t height = 600,
                    const seed_t      seed   = 0);

        void update(void);

        const World &getWorld(void) const noexcept;

    private:
        Time  _time;
        World _world;
};

#endif /* __SIMULATION_HPP__ */
