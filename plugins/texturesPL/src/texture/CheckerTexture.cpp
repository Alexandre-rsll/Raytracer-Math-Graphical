/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** CheckerTexture
*/

#include <cmath>

#include "texture/CheckerTexture.hpp"

namespace texturesPL {

    CheckerTexture::CheckerTexture(
        std::unique_ptr<core::TextureAccesser> evenTexture,
        std::unique_ptr<core::TextureAccesser> oddTexture,
        double scale
    )
        : _evenTexture(std::move(evenTexture)),
          _oddTexture(std::move(oddTexture)),
          _evenPtr(_evenTexture->ptr()),
          _oddPtr(_oddTexture->ptr()),
          _scale(scale <= 0.0 ? 10.0 : scale)
    {}

    core::Color CheckerTexture::getColor(double u, double v) const
    {
        const int x = static_cast<int>(std::floor(u * _scale));
        const int y = static_cast<int>(std::floor(v * _scale));

        if ((x + y) % 2 == 0)
            return _evenPtr->getColor(u, v);
        return _oddPtr->getColor(u, v);
    }

}
