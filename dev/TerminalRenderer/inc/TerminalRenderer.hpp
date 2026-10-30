#ifndef __TERMINAL_RENDERER_HPP__
#define __TERMINAL_RENDERER_HPP__

#include <cstdint>
#include <ostream>

#include "World.hpp"

class TerminalRenderer
{
    public:
        void render(
            const World  &world,
            std::ostream &output) const;
};

#endif /* __TERMINAL_RENDERER_HPP__ */
