/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** PrimitivePlugin
*/

#include "PrimitivesPlugin.hpp"

#include "factory/ConeEntityFactory.hpp"
#include "factory/CylinderEntityFactory.hpp"
#include "factory/LimitedConeEntityFactory.hpp"
#include "factory/LimitedCylinderEntityFactory.hpp"
#include "factory/PlaneEntityFactory.hpp"
#include "factory/SphereEntityFactory.hpp"
#include "factory/TorusEntityFactory.hpp"
#include "factory/TriangleEntityFactory.hpp"
#include "factory/MobiusEntityFactory.hpp"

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
        registries.getEntityFactoryRegistry().addToRegistry("cone", std::make_unique<primitivesPL::ConeEntityFactory>());
        registries.getEntityFactoryRegistry().addToRegistry("cylinder", std::make_unique<primitivesPL::CylinderEntityFactory>());
        registries.getEntityFactoryRegistry().addToRegistry("limited_cone", std::make_unique<primitivesPL::LimitedConeEntityFactory>());
        registries.getEntityFactoryRegistry().addToRegistry("limited_cylinder", std::make_unique<primitivesPL::LimitedCylinderEntityFactory>());
        registries.getEntityFactoryRegistry().addToRegistry("plane", std::make_unique<primitivesPL::PlaneEntityFactory>());
        registries.getEntityFactoryRegistry().addToRegistry("sphere", std::make_unique<primitivesPL::SphereEntityFactory>());
        registries.getEntityFactoryRegistry().addToRegistry("torus", std::make_unique<primitivesPL::TorusEntityFactory>());
        registries.getEntityFactoryRegistry().addToRegistry("triangle", std::make_unique<primitivesPL::TriangleEntityFactory>());
        registries.getEntityFactoryRegistry().addToRegistry("mobius", std::make_unique<primitivesPL::MobiusEntityFactory>());
    }
}
