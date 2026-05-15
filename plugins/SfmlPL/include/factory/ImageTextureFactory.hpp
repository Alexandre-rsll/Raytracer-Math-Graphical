/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** ImageTextureFactory
*/

#ifndef IMAGETEXTUREFACTORY_HPP
    #define IMAGETEXTUREFACTORY_HPP

    #include "core/ITextureFactory.hpp"
    #include "core/ProgramException.hpp"

namespace sfmlPL {

    class ImageTextureFactoryException : public ProgramException {
    public:
        explicit ImageTextureFactoryException(const std::string &msg)
            : ProgramException(msg) {}

        explicit ImageTextureFactoryException(
            const std::string &msg,
            const std::exception &reason)
            : ProgramException(msg, reason) {}
    };

    class ImageTextureFactory : public core::ITextureFactory {
    public:
        ImageTextureFactory() = default;
        ~ImageTextureFactory() override = default;

        [[nodiscard]]
        std::unique_ptr<core::ITexture> build(
            core::SceneParser &parser,
            const libconfig::Setting &config
        ) const override;
    };

}

#endif // IMAGETEXTUREFACTORY_HPP