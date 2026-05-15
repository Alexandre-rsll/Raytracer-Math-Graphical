/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** ImageTexture
*/

#include <algorithm>

#include "core/ProgramException.hpp"
#include "texture/ImageTexture.hpp"

namespace sfmlPL {

    ImageTexture::ImageTexture(const std::string &path)
    {
        if (!_image.loadFromFile(path)) {
            throw ProgramException("Cannot load image texture: " + path);
        }

        const sf::Vector2u size = _image.getSize();

        _width = size.x;
        _height = size.y;

        if (_width == 0 || _height == 0) {
            throw ProgramException("Invalid image texture size: " + path);
        }
    }

    core::Color ImageTexture::getColor(double u, double v) const
    {
        u = std::clamp(u, 0.0, 1.0);
        v = std::clamp(v, 0.0, 1.0);

        const auto x = static_cast<unsigned int>(
            u * static_cast<double>(_width - 1)
        );

        const auto y = static_cast<unsigned int>(
            (1.0 - v) * static_cast<double>(_height - 1)
        );

        const sf::Color pixel = _image.getPixel(x, y);

        return core::Color(
            static_cast<double>(pixel.r) / 255.0,
            static_cast<double>(pixel.g) / 255.0,
            static_cast<double>(pixel.b) / 255.0
        );
    }

}