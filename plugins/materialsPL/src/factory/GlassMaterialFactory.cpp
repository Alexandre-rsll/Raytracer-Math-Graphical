/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** GlassMaterialFactory
*/

#include "factory/GlassMaterialFactory.hpp"

#include "core/SceneParser.hpp"
#include "material/GlassMaterial.hpp"

namespace materialsPL {

    std::unique_ptr<core::IMaterial> GlassMaterialFactory::build(
        core::SceneParser &parser,
        const libconfig::Setting &config
    ) const
    {
        try {
            auto texture = parser.buildTexture(config, "texture");

            double ior = core::SceneParser::buildDouble(config, "ior", true);

            if (ior <= 0.0)
                ior = 1.5;

            return std::make_unique<GlassMaterial>(
                std::move(texture),
                ior
            );
        } catch (const std::exception &e) {
            throw GlassMaterialFactoryException("Impossible to build GlassMaterial", e);
        }
    }

}
