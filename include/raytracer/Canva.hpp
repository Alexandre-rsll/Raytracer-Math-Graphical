/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** Canva
*/

#ifndef CANVA_HPP
    #define CANVA_HPP

    #include "raytracer/Color.hpp"

namespace raytracer {

    class Canva {
    public:

        explicit Canva(const std::uint16_t width, const std::uint16_t height) : _width(width), _height(height)
        {
            grid = new std::uint8_t[height * width * 3];
        }

        ~Canva()
        {
            delete[] grid;
        }

        Canva(const Canva &) = delete;
        Canva &operator=(const Canva &) = delete;
        Canva(Canva &&other) = delete;
        Canva &operator=(Canva &&other) = delete;

        void pushPixel(const std::uint16_t x, const std::uint16_t y, const Color &color)
        {
            if (x > _width || y > _height) {
                return;
            }
            grid[(x + y * _width) * 3] = color.ir();
            grid[(x + y * _width) * 3 + 1] = color.ig();
            grid[(x + y * _width) * 3 + 1] = color.ib();
        }

        void clear()
        {
            std::memset(grid, 0, _width * _height * 3);
        }

        Color getPixel(const std::uint16_t x, const std::uint16_t y) const
        {
            if (x > _width || y > _height) {
                return {};
            }
            return Color(
                static_cast<double>(grid[(x + y * _width) * 3]) / 255,
                static_cast<double>(grid[(x + y * _width) * 3 + 1]) / 255,
                static_cast<double>(grid[(x + y * _width) * 3 + 2]) / 255
            );
        }

    private:
        std::uint16_t _width;
        std::uint16_t _height;

        std::uint8_t *grid;
    };

}

#endif //CANVA_HPP