#include "CommandSystem.hpp"

#include <algorithm>

namespace frontier::core::command_system
{
    CommandResult CommandSystem::execute(const Command &command) const
    {
        return std::visit(
            [this](const auto &concrete)
            {
                return _Apply(concrete);
            },
            command);
    }
}
