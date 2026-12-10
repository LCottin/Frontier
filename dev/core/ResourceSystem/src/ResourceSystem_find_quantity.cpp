#include "ResourceSystem.hpp"

namespace frontier::core::resource_system
{
    resource::quantity_t ResourceSystem::findQuantity(
                const resource::ResourceStacks &stacks,
                const resource::Resource        resourceType) const noexcept
    {
        resource::quantity_t quantity = 0;

        for (const resource::ResourceStack &stack : stacks)
        {
            if (stack.resource == resourceType)
            {
                quantity += stack.quantity;
            }
        }

        return quantity;
    }
}
