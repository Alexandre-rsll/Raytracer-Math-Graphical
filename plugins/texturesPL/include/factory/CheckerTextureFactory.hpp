/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** CheckerTextureFactory
*/

#ifndef CHECKERTEXTUREFACTORY_HPP
    #define CHECKERTEXTUREFACTORY_HPP

    #include "core/ITextureFactory.hpp"
    #include "core/ProgramException.hpp"

namespace texturesPL {

    class CheckerTextureFactoryException : public ProgramException {
    public:
        explicit CheckerTextureFactoryException(const std::string &msg)
            : ProgramException(msg) {}

        explicit CheckerTextureFactoryException(
            const std::string &msg,
            const std::exception &reason)
            : ProgramException(msg, reason) {}
    };

    class CheckerTextureFactory : public core::ITextureFactory {
    public:
        CheckerTextureFactory() = default;
        ~CheckerTextureFactory() override = default;

        [[nodiscard]]
        std::unique_ptr<core::ITexture> build(
            core::SceneParser &parser,
            const libconfig::Setting &config
        ) const override;
    };

}

#endif // CHECKERTEXTUREFACTORY_HPP
