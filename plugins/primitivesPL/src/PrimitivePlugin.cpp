/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** PrimitivePlugin
*/

#include "PrimitivePlugin.hpp"

#include "factory/SphereEntityFactory.hpp"

namespace primitivePL {
    void PrimitivePlugin::initialize(cli::CLIManager &cliManager) {}

    void PrimitivePlugin::start(core::IEngineAPI &api) {}

    void PrimitivePlugin::stop() {}

    void PrimitivePlugin::waitEnd() {}

    bool PrimitivePlugin::isFinished() const
    {
        return true;
    }

    const std::string &PrimitivePlugin::getName() const
    {
        return PLUGIN_NAME;
    }

    void PrimitivePlugin::load(core::Registries &registries)
    {
        registries.getEntityFactoryRegistry().addToRegistry("sphere", std::make_unique<primitivesPL::SphereEntityFactory>());
    }
}
