#include "SimulationController.hpp"

#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/godot.hpp>

using namespace godot;

static void initialize_frontier_module(ModuleInitializationLevel level)
{
    if (level != MODULE_INITIALIZATION_LEVEL_SCENE)
        return;

    ClassDB::register_class<frontier::rendering::gui::simulation_controller::SimulationController>();
}

static void uninitialize_frontier_module(ModuleInitializationLevel level)
{
    if (level != MODULE_INITIALIZATION_LEVEL_SCENE)
        return;
}

extern "C"
{
    GDExtensionBool GDE_EXPORT frontier_gui_entry(
        GDExtensionInterfaceGetProcAddress   get_proc_address,
        const GDExtensionClassLibraryPtr     library,
        GDExtensionInitialization           *initialization)
    {
        GDExtensionBinding::InitObject init_object(
            get_proc_address,
            library,
            initialization);

        init_object.register_initializer(initialize_frontier_module);
        init_object.register_terminator(uninitialize_frontier_module);
        init_object.set_minimum_library_initialization_level(
            MODULE_INITIALIZATION_LEVEL_SCENE);

        return init_object.init();
    }
}
