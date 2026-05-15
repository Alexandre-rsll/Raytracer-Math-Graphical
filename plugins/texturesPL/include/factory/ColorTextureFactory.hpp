/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** ColorTextureFactory
*/

#ifndef RAYTRACERCOLORTEXTUREFACTORY_HPP
    #define RAYTRACERCOLORTEXTUREFACTORY_HPP

    #include <memory>

    #include "core/ITextureFactory.hpp"
    #include "core/SceneParser.hpp"

namespace texturesPL {

    class ColorTextureFactoryException : public ProgramException {
    public:
        explicit ColorTextureFactoryException(const std::string &msg) : ProgramException(msg) {}
        explicit ColorTextureFactoryException(const std::string &msg, const std::exception &reason) : ProgramException(msg, reason) {}
    };

    class ColorTextureFactory : public core::ITextureFactory {
    public:
        explicit ColorTextureFactory() = default;
        ~ColorTextureFactory() override = default;

        [[nodiscard]]
        std::unique_ptr<core::ITexture> build(core::SceneParser& parser, const libconfig::Setting& config) const override;
    };
}

#endif //RAYTRACERCOLORTEXTUREFACTORY_HPP
