#include "SimulationController.hpp"

namespace frontier::rendering::gui::simulation_controller
{
    void SimulationController::stopMoveSurvivor(const std::int64_t survivorId)
    {
        survivor::survivorID_t id;

        if ((_Simulation != nullptr) && (_ValueToSurvivorId(survivorId, id) == true))
        {
            _Simulation->clearMoveIntent(id);
        }
    }
}
