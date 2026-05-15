/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** ColorTexture
*/

#include "texture/ColorTexture.hpp"

namespace texturesPL {
    ColorTexture::ColorTexture(const core::Color &color) :
    _color(color)
    {
    }

    core::Color ColorTexture::getColor(const double u, const double v) const
    {
        (void) u;
        (void) v;
        return _color;
    }
}
