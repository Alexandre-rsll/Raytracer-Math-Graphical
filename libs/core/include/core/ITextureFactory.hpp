/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** ITextureFactory
*/

#ifndef ITEXTUREFACTORY_HPP
    #define ITEXTUREFACTORY_HPP

    #include <libconfig.h++>
    #include <memory>

    #include "core/ITexture.hpp"

namespace core {

    class SceneParser;

    class ITextureFactory {
    public:
        virtual ~ITextureFactory() = default;

        [[nodiscard]]
        virtual std::unique_ptr<ITexture> build(SceneParser &parser, const libconfig::Setting &config) const = 0;
    };
}

#endif //ITEXTUREFACTORY_HPP