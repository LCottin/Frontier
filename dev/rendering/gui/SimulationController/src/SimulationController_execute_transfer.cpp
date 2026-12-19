#include "Binding.hpp"
#include "SimulationController.hpp"

#include <godot_cpp/variant/string.hpp>
#include <godot_cpp/variant/utility_functions.hpp>

namespace frontier::rendering::gui::simulation_controller
{
    namespace binding = frontier::rendering::gui::binding;

    godot::Dictionary SimulationController::_ExecuteTransfer(
        const bool                   gather,
        const std::int64_t           survivorId,
        const std::int64_t           resourceId,
        const std::int64_t           quantity) const
    {
        if (_CommandSystem == nullptr)
        {
            godot::UtilityFunctions::push_error(
                godot::String("SimulationController: command system is not initialized"));
            return binding::invalidArgumentResult();
        }

        frontier::core::command_system::Command order;

        if (binding::toTransferCommand(gather, survivorId, resourceId, quantity, order) == false)
        {
            return binding::invalidArgumentResult();
        }

        return binding::toVariant(_CommandSystem->execute(order));
    }
}
