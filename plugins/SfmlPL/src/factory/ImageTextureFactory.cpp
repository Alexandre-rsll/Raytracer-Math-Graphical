/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** ImageTextureFactory
*/

#include "factory/ImageTextureFactory.hpp"

#include "core/SceneParser.hpp"
#include "texture/ImageTexture.hpp"

namespace sfmlPL {

    std::unique_ptr<core::ITexture> ImageTextureFactory::build(
        core::SceneParser &parser,
        const libconfig::Setting &config
    ) const
    {
        (void)parser;

        try {
            if (!config.exists("path")) {
                throw ImageTextureFactoryException(
                    "ImageTexture requires a 'path' key"
                );
            }
            const std::string path = config.lookup("path");
            return std::make_unique<ImageTexture>(path);
        } catch (const std::exception &e) {
            throw ImageTextureFactoryException("Impossible to build ImageTexture", e);
        }
    }

}