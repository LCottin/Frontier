#ifndef __RESOURCE_SYSTEM_HPP__
#define __RESOURCE_SYSTEM_HPP__

#include "Resource.hpp"
#include "Survivor.hpp"
#include "World.hpp"

namespace frontier::core::resource_system
{
    namespace resource = frontier::core::resource;
    namespace survivor = frontier::core::survivor;
    namespace world    = frontier::core::world;

    class ResourceSystem
    {
        public:
            resource::quantity_t tryGather(
                survivor::Survivor         &survivor,
                const resource::Resource    resource,
                const resource::quantity_t  quantity,
                world::World               &world)    const noexcept;

            resource::quantity_t tryDrop(
                survivor::Survivor         &survivor,
                const resource::Resource    resource,
                const resource::quantity_t  quantity,
                world::World               &world)    const noexcept;

            resource::quantity_t findQuantity(
                const resource::ResourceStacks &stacks,
                const resource::Resource        resourceType) const noexcept;
    };
}

#endif /* __RESOURCE_SYSTEM_HPP__ */
