#ifndef __TIME_HPP__
#define __TIME_HPP__

#include <cstdint>

using tick_t = std::uint64_t;

class Time
{
    public:
        Time() noexcept;
        void update(void) noexcept;
        tick_t getTick(void) const noexcept;

    private:
        tick_t _tick;
};

#endif /* __TIME_HPP__ */
