/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** FlatColorMaterialFactory
*/

#include "core/Color.hpp"
#include "factory/FlatColorMaterialFactory.hpp"

#include "core/SceneParser.hpp"
#include "material/FlatColorMaterial.hpp"

namespace materialsPL {
    std::unique_ptr<core::IMaterial> FlatColorMaterialFactory::build(core::SceneParser &parser, const libconfig::Setting &config) const
    {
        try {
            core::Color color = core::SceneParser::buildColor(config, "color");
            return std::make_unique<FlatColorMaterial>(color);
        } catch (const std::exception &e) {
            throw FlatColorMaterialFactoryException("Impossible to build FlatColor", e);
        }
    }
}
