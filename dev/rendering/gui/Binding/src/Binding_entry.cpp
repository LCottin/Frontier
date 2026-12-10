#include "SimulationController.hpp"

#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/godot.hpp>

using namespace godot;

static void Binding_initializeFrontierModule(ModuleInitializationLevel level)
{
    if (level != MODULE_INITIALIZATION_LEVEL_SCENE)
        return;

    GDREGISTER_RUNTIME_CLASS(frontier::rendering::gui::simulation_controller::SimulationController)
}

static void Binding_uninitializeFrontierModule(ModuleInitializationLevel level)
{
    if (level != MODULE_INITIALIZATION_LEVEL_SCENE)
        return;
}

extern "C"
{
    GDExtensionBool GDE_EXPORT Binding_entry(
        GDExtensionInterfaceGetProcAddress   get_proc_address,
        const GDExtensionClassLibraryPtr     library,
        GDExtensionInitialization           *initialization)
    {
        GDExtensionBinding::InitObject init_object(
            get_proc_address,
            library,
            initialization);

        init_object.register_initializer(Binding_initializeFrontierModule);
        init_object.register_terminator(Binding_uninitializeFrontierModule);
        init_object.set_minimum_library_initialization_level(
            MODULE_INITIALIZATION_LEVEL_SCENE);

        return init_object.init();
    }
}
