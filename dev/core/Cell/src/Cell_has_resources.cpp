#include "Cell.hpp"

#include <algorithm>

namespace frontier::core::cell
{
    bool Cell::hasResources(void) const noexcept
    {
        return std::any_of(
                    _Resources.begin(),
                    _Resources.end(),
                    [](const resource::quantity_t quantity)
                    {
                        return (quantity > 0U);
                    });
    }
}
