#ifndef __SIMULATION_CONTROLLER_HPP__
#define __SIMULATION_CONTROLLER_HPP__

#include <cstddef>
#include <memory>

#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/variant/dictionary.hpp>
#include <godot_cpp/variant/packed_byte_array.hpp>
#include <godot_cpp/variant/packed_string_array.hpp>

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
        inline constexpr std::size_t   WORLD_WIDTH  = 64U;
        inline constexpr std::size_t   WORLD_HEIGHT = 64U;
        inline constexpr world::seed_t WORLD_SEED   = world::constants::DEFAULT_SEED;
        inline constexpr std::size_t   SURVIVOR_NB  = 1U;
    }

    class SimulationController: public godot::Node
    {
        GDCLASS(SimulationController, godot::Node)

        public:
            SimulationController(void);
            void update(void);

            godot::Dictionary   getSnapshot(void)              const;
            godot::Dictionary   getWorldConfiguration(void)    const;

            void moveSurvivorDown(const survivor::survivorID_t survivor_id)     const noexcept;
            void moveSurvivorUp(const survivor::survivorID_t survivor_id)       const noexcept;
            void moveSurvivorLeft(const survivor::survivorID_t survivor_id)     const noexcept;
            void moveSurvivorRight(const survivor::survivorID_t survivor_id)    const noexcept;

        protected:
            static void _bind_methods(void);

        private:
            std::unique_ptr<simulation::Simulation> _Simulation;

            godot::PackedByteArray   _GetTerrainMap(void)   const;
            godot::PackedStringArray _GetTerrainNames(void) const;
    };
}

#endif /* __SIMULATION_CONTROLLER_HPP__ */
