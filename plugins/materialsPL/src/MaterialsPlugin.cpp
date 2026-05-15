/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** MaterialsPlugin
*/

#include "MaterialsPlugin.hpp"

#include "factory/FlatMaterialFactory.hpp"
#include "factory/GlassMaterialFactory.hpp"
#include "factory/MirrorMaterialFactory.hpp"
#include "factory/TransparentMaterialFactory.hpp"

namespace materialsPL {
    const std::string &MaterialsPlugin::getName() const
    {
        return PLUGIN_NAME;
    }

    void MaterialsPlugin::initialize(cli::CLIManager &cliManager) {}

    void MaterialsPlugin::load(core::Registries &registries)
    {
        registries.getMaterialFactoryRegistry().addToRegistry("flat", std::make_unique<FlatMaterialFactory>());
        registries.getMaterialFactoryRegistry().addToRegistry("transparent", std::make_unique<TransparentMaterialFactory>());
        registries.getMaterialFactoryRegistry().addToRegistry("mirror", std::make_unique<MirrorMaterialFactory>());
        registries.getMaterialFactoryRegistry().addToRegistry("glass", std::make_unique<GlassMaterialFactory>());
    }

    void MaterialsPlugin::start(core::IEngineAPI &api) {}

    void MaterialsPlugin::stop() {}

    void MaterialsPlugin::waitEnd() {}

    bool MaterialsPlugin::isFinished() const
    {
        return true;
    }
}
