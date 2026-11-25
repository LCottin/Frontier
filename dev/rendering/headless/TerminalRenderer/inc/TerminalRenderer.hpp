#ifndef __TERMINAL_RENDERER_HPP__
#define __TERMINAL_RENDERER_HPP__

#include <cstdint>
#include <ostream>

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
    };
}

#endif /* __TERMINAL_RENDERER_HPP__ */
