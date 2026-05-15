/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** ColorTextureFactory
*/

#include "factory/ColorTextureFactory.hpp"
#include "texture/ColorTexture.hpp"

namespace texturesPL {
    std::unique_ptr<core::ITexture> ColorTextureFactory::build(core::SceneParser &parser, const libconfig::Setting &config) const
    {
        try {
            const core::Color color = core::SceneParser::buildColor(config, "color");
            return std::make_unique<ColorTexture>(color);
        } catch (const std::exception &e) {
            throw ColorTextureFactoryException("Impossible to build ColorTexture at '" + config.getPath() + "'", e);
        }
    }
}
