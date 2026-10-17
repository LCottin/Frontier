#ifndef __TIME_HPP__
#define __TIME_HPP__

#include <cstdint>

using Tick = std::uint64_t;

class Time
{
    public:
        Time() noexcept;
        void update(void) noexcept;
        Tick getTick(void) const noexcept;

    private:
        Tick _tick;
};

#endif /* __TIME_HPP__ */
