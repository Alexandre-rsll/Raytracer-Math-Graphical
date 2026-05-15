/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** CheckerTextureFactory
*/

#include "factory/CheckerTextureFactory.hpp"
#include "core/SceneParser.hpp"
#include "texture/CheckerTexture.hpp"

namespace texturesPL {

    std::unique_ptr<core::ITexture> CheckerTextureFactory::build(
        core::SceneParser &parser,
        const libconfig::Setting &config
    ) const
    {
        try {
            auto evenTexture = parser.buildTexture(config, "even");
            auto oddTexture = parser.buildTexture(config, "odd");

            double scale = core::SceneParser::buildDouble(
                config,
                "scale",
                true
            );

            if (scale <= 0.0)
                scale = 10.0;

            return std::make_unique<CheckerTexture>(
                std::move(evenTexture),
                std::move(oddTexture),
                scale
            );
        } catch (const std::exception &e) {
            throw CheckerTextureFactoryException("Impossible to build CheckerTexture",e);
        }
    }

}
