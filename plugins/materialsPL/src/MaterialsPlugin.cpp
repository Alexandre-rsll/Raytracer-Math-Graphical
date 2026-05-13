/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** MaterialsPlugin
*/

#include "MaterialsPlugin.hpp"

#include "factory/FlatColorMaterialFactory.hpp"
#include "factory/MirrorMaterialFactory.hpp"

namespace materialsPL {
    const std::string &MaterialsPlugin::getName() const
    {
        return PLUGIN_NAME;
    }

    void MaterialsPlugin::initialize(cli::CLIManager &cliManager) {}

    void MaterialsPlugin::load(core::Registries &registries)
    {
        registries.getMaterialFactoryRegistry().addToRegistry("flat_color", std::make_unique<FlatColorMaterialFactory>());
        registries.getMaterialFactoryRegistry().addToRegistry("mirror", std::make_unique<MirrorMaterialFactory>());
    }

    void MaterialsPlugin::start(core::IEngineAPI &api) {}

    void MaterialsPlugin::stop() {}

    void MaterialsPlugin::waitEnd() {}

    bool MaterialsPlugin::isFinished() const
    {
        return true;
    }
}
