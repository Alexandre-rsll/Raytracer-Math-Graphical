/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** MirrorMaterialFactory
*/

#include "core/Color.hpp"
#include "core/SceneParser.hpp"

#include "factory/MirrorMaterialFactory.hpp"
#include "material/MirrorMaterial.hpp"

namespace materialsPL {
    std::unique_ptr<core::IMaterial> MirrorMaterialFactory::build(core::SceneParser &parser, const libconfig::Setting &config) const
    {
        try {
            core::Color reflectance = core::SceneParser::buildColor(config, "reflectance");
            return std::make_unique<MirrorMaterial>(reflectance);
        } catch (const std::exception &e) {
            throw MirrorMaterialFactoryException("Impossible to build FlatColor", e);
        }
    }
}
