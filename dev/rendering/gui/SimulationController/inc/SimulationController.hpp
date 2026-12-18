#ifndef __SIMULATION_CONTROLLER_HPP__
#define __SIMULATION_CONTROLLER_HPP__

#include <cstddef>
#include <cstdint>
#include <memory>

#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/variant/dictionary.hpp>
#include <godot_cpp/variant/packed_byte_array.hpp>
#include <godot_cpp/variant/packed_string_array.hpp>

#include "Simulation.hpp"
#include "World.hpp"
#include "Survivor.hpp"
#include "CommandSystem.hpp"
#include "Resource.hpp"
#include "Binding.hpp"

namespace frontier::rendering::gui::simulation_controller
{
    namespace simulation     = frontier::core::simulation;
    namespace survivor       = frontier::core::survivor;
    namespace world          = frontier::core::world;
    namespace command_system = frontier::core::command_system;
    namespace resource       = frontier::core::resource;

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

            godot::Array        getSurvivorTileResources(const survivor::survivorID_t survivor_Id) const;
            godot::Array        getSurvivorInventory(const survivor::survivorID_t survivor_Id)     const;

            void moveSurvivorDown(const survivor::survivorID_t survivor_Id)     const noexcept;
            void moveSurvivorUp(const survivor::survivorID_t survivor_Id)       const noexcept;
            void moveSurvivorLeft(const survivor::survivorID_t survivor_Id)     const noexcept;
            void moveSurvivorRight(const survivor::survivorID_t survivor_Id)    const noexcept;

            godot::Dictionary gatherResource(
                const std::int64_t           survivor_Id,
                const std::int64_t           resourceId,
                const std::int64_t           quantity);

            godot::Dictionary dropResource(
                const std::int64_t           survivor_Id,
                const std::int64_t           resourceId,
                const std::int64_t           quantity);


        protected:
            static void _bind_methods(void);

        private:
            std::unique_ptr<simulation::Simulation>        _Simulation;
            std::unique_ptr<command_system::CommandSystem> _CommandSystem;

            godot::PackedByteArray   _GetTerrainMap(void)   const;
            godot::PackedStringArray _GetTerrainNames(void) const;

            godot::Dictionary _ExecuteTransfer(
                bool gather,
                const std::int64_t survivor_Id,
                const std::int64_t resourceId,
                const std::int64_t quantity) const;

    };
}

#endif /* __SIMULATION_CONTROLLER_HPP__ */
