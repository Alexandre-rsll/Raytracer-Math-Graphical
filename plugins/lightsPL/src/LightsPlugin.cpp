/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** PrimitivePlugin
*/

#include "LightsPlugin.hpp"

#include "factory/GlobalLightFactory.hpp"
#include "factory/PointLightFactory.hpp"

namespace lightsPL {
    void LightsPlugin::initialize(cli::CLIManager &cliManager) {}

    void LightsPlugin::start(core::IEngineAPI &api) {}

    void LightsPlugin::stop() {}

    void LightsPlugin::waitEnd() {}

    bool LightsPlugin::isFinished() const
    {
        return true;
    }

    const std::string &LightsPlugin::getName() const
    {
        return PLUGIN_NAME;
    }

    void LightsPlugin::load(core::Registries &registries)
    {
        registries.getLightFactory().addToRegistry("global", std::make_unique<GlobalLightFactory>());
        registries.getLightFactory().addToRegistry("point", std::make_unique<PointLightFactory>());
    }
}
