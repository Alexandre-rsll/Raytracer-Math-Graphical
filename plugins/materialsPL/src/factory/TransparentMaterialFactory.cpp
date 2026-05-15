/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** TransparentMaterialFactory
*/

#include "factory/TransparentMaterialFactory.hpp"
#include "core/SceneParser.hpp"
#include "material/TransparentMaterial.hpp"

namespace materialsPL {

    std::unique_ptr<core::IMaterial> TransparentMaterialFactory::build(
        core::SceneParser &parser,
        const libconfig::Setting &config
    ) const
    {
        try {
            auto texture = parser.buildTexture(config, "texture");
            double opacity = core::SceneParser::buildDouble(
                config,
                "opacity",
                true
            );

            if (!config.exists("opacity"))
                opacity = 0.5;

            return std::make_unique<TransparentMaterial>(
                std::move(texture),
                opacity
            );
        } catch (const std::exception &e) {
            throw TransparentMaterialFactoryException(
                "Impossible to build TransparentMaterial",
                e
            );
        }
    }

}