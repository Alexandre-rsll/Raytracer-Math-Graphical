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
            std::unique_ptr<core::ITexture> texture = parser.buildTexture(config, "texture");
            return std::make_unique<FlatMaterial>(std::make_unique<core::TextureAccesser>(std::move(texture)));
        } catch (const std::exception &e) {
            throw FlatMaterialFactoryException("Impossible to build FlatColor", e);
        }
    }
}
