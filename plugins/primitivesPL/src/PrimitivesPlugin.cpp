/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** PrimitivePlugin
*/

#include "PrimitivesPlugin.hpp"

#include "factory/SphereEntityFactory.hpp"

namespace primitivePL {
    void PrimitivesPlugin::initialize(cli::CLIManager &cliManager) {}

    void PrimitivesPlugin::start(core::IEngineAPI &api) {}

    void PrimitivesPlugin::stop() {}

    void PrimitivesPlugin::waitEnd() {}

    bool PrimitivesPlugin::isFinished() const
    {
        return true;
    }

    const std::string &PrimitivesPlugin::getName() const
    {
        return PLUGIN_NAME;
    }

    void PrimitivesPlugin::load(core::Registries &registries)
    {
        registries.getEntityFactoryRegistry().addToRegistry("sphere", std::make_unique<primitivesPL::SphereEntityFactory>());
    }
}
