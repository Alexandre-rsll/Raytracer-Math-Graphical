/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** FlatColorMaterialFactory
*/

#include "core/Color.hpp"
#include "factory/FlatMaterialFactory.hpp"

#include "core/SceneParser.hpp"
#include "material/FlatMaterial.hpp"

namespace materialsPL {
    std::unique_ptr<core::IMaterial> FlatMaterialFactory::build(core::SceneParser &parser, const libconfig::Setting &config) const
    {
        try {
            auto texture = parser.buildTexture(config, "texture");
            return std::make_unique<FlatMaterial>(std::move(texture));
        } catch (const std::exception &e) {
            throw FlatMaterialFactoryException("Impossible to build FlatColor", e);
        }
    }
}
