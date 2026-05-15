/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** ITexture
*/

#ifndef ITEXTURE_HPP
    #define ITEXTURE_HPP

    #include "core/TAccesser.hpp"
    #include "core/Color.hpp"

namespace core {

    class ITexture {
    public:
        virtual ~ITexture() = default;

        [[nodiscard]]
        virtual Color getColor(double u, double v) const = 0;
    };

    using TextureAccesser = TAccesser<ITexture>;
}

#endif //ITEXTURE_HPP