#ifndef __TERMINAL_RENDERER_HPP__
#define __TERMINAL_RENDERER_HPP__

#include <cstdint>
#include <ostream>
#include <string>
#include <vector>

#include "Simulation.hpp"

namespace frontier::rendering::terminal_renderer
{
    namespace constants
    {
        inline constexpr std::size_t COORDINATE_DIGIT_BASE = 10U;
    }

    namespace simulation = frontier::core::simulation;

    class TerminalRenderer
    {
        public:
            void render(
                const simulation::Simulation &simulation,
                std::ostream                 &output) const;

        private:
                std::vector<std::string> _Map(const simulation::Simulation &simulation) const;

                /* e.g. "Inventory: [w x20] [w x5] [b x3] (3/8 slots)" */
                std::string _InventoryLine(const simulation::survivor::Survivor &survivor) const;

                /* e.g. "Available resources: W=0, S=10, F=0, B=2" */
                std::string _AvailableResourcesLine(
                    const simulation::survivor::Survivor &survivor,
                    const simulation::world::World       &world)    const;
    };
}

#endif /* __TERMINAL_RENDERER_HPP__ */
