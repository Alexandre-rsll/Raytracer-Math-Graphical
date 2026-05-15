/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** CheckerTexture
*/

#ifndef CHECKERTEXTURE_HPP
    #define CHECKERTEXTURE_HPP

    #include <memory>

    #include "core/ITexture.hpp"

namespace texturesPL {

    class CheckerTexture : public core::ITexture {
    public:
        CheckerTexture(
            std::unique_ptr<core::TextureAccesser> evenTexture,
            std::unique_ptr<core::TextureAccesser> oddTexture,
            double scale
        );

        [[nodiscard]]
        core::Color getColor(double u, double v) const override;

    private:
        std::unique_ptr<core::TextureAccesser> _evenTexture;
        std::unique_ptr<core::TextureAccesser> _oddTexture;
        const core::ITexture *_evenPtr;
        const core::ITexture *_oddPtr;
        double _scale;
    };

}

#endif // CHECKERTEXTURE_HPP
