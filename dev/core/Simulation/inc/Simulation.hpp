#ifndef __SIMULATION_HPP__
#define __SIMULATION_HPP__

#include <cstdint>
#include <vector>

#include "Time.hpp"
#include "World.hpp"
#include "Survivor.hpp"
#include "NeedsSystem.hpp"
#include "MovementSystem.hpp"

class Simulation
{
    public:
        explicit Simulation(
                    const std::size_t width     = 800,
                    const std::size_t height    = 600,
                    const seed_t      seed      = 0,
                    const std::size_t survivors = 10);

        void update(void);

        const World                 &getWorld(void)     const noexcept;
        const std::vector<Survivor> &getSurvivors(void) const noexcept;

        bool tryMoveSurvivor(
                survivorID_t id,
                Direction    direction) noexcept;

    private:
        Time                  _Time;
        World                 _World;
        std::vector<Survivor> _Survivors;
        NeedsSystem           _NeedsSystem;
        MovementSystem        _MovementSystem;

        void removeDeadSurvivors(void) noexcept;
};

#endif /* __SIMULATION_HPP__ */
