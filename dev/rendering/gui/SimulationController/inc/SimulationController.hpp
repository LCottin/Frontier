#ifndef __SIMULATION_CONTROLLER_HPP__
#define __SIMULATION_CONTROLLER_HPP__

#include <cstddef>
#include <memory>

#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/variant/dictionary.hpp>

#include "Simulation.hpp"
#include "World.hpp"
#include "Survivor.hpp"

namespace frontier::rendering::gui::simulation_controller
{
    namespace simulation = frontier::core::simulation;
    namespace survivor   = frontier::core::survivor;
    namespace world      = frontier::core::world;

    namespace constants
    {
        inline constexpr std::size_t   WORLD_WIDTH  = world::constants::DEFAULT_WIDTH;
        inline constexpr std::size_t   WORLD_HEIGHT = world::constants::DEFAULT_HEIGHT;
        inline constexpr world::seed_t WORLD_SEED   = world::constants::DEFAULT_SEED;
        inline constexpr std::size_t   SURVIVOR_NB  = 1U;
    }

    class SimulationController: public godot::Node
    {
        GDCLASS(SimulationController, godot::Node)

        public:
            SimulationController(void);
            void update(void);
            godot::Dictionary getSnapshot() const;

        protected:
            static void _bind_methods(void);

        private:
            std::unique_ptr<simulation::Simulation> _Simulation;
    };
}

#endif /* __SIMULATION_CONTROLLER_HPP__ */
