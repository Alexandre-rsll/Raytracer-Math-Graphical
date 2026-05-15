/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** ImageTexture
*/

#ifndef IMAGETEXTURE_HPP
    #define IMAGETEXTURE_HPP

    #include <SFML/Graphics/Image.hpp>

    #include "core/ITexture.hpp"

namespace sfmlPL {

    class ImageTexture : public core::ITexture {
    public:
        explicit ImageTexture(const std::string &path);

        [[nodiscard]]
        core::Color getColor(double u, double v) const override;

    private:
        sf::Image _image;
        unsigned int _width;
        unsigned int _height;
    };

}

#endif // IMAGETEXTURE_HPP
