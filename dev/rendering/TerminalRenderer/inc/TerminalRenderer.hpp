#ifndef __TERMINAL_RENDERER_HPP__
#define __TERMINAL_RENDERER_HPP__

#include <cstdint>
#include <ostream>

#include "Simulation.hpp"

class TerminalRenderer
{
    public:
        void render(
            const Simulation  &simulation,
            std::ostream      &output) const;

    private:
            std::vector<std::string> _Map(const Simulation &simulation) const;
};

#endif /* __TERMINAL_RENDERER_HPP__ */
