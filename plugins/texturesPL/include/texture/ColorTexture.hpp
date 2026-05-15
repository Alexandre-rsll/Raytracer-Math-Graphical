/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** ColorTexture
*/

#ifndef COLORTEXTURE_HPP
    #define COLORTEXTURE_HPP

    #include "core/Color.hpp"
    #include "core/ITexture.hpp"

namespace texturesPL {

    class ColorTexture : public core::ITexture {
    public:
        explicit ColorTexture(const core::Color &color);

        [[nodiscard]]
        core::Color getColor(double u, double v) const override;

    private:
        core::Color _color;
    };
}

#endif //COLORTEXTURE_HPP
