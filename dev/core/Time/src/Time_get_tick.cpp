#include "Time.hpp"

namespace frontier::core::time
{
    tick_t Time::getTick(void) const noexcept
    {
        return _Tick;
    }
}
