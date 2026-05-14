/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** Canva
*/

#ifndef CANVA_HPP
    #define CANVA_HPP

    #include <cstring>

    #include "core/Color.hpp"

namespace core {

    class Canva {
    public:

        explicit Canva(const std::uint16_t width = 0, const std::uint16_t height = 0) : _width(width), _height(height)
        {
            grid = new std::uint8_t[height * width * 4];
        }

        ~Canva()
        {
            delete[] grid;
        }

        Canva(const Canva &) = delete;
        Canva &operator=(const Canva &) = delete;
        Canva(Canva &&other) = delete;
        Canva &operator=(Canva &&other) = delete;

        void pushPixel(const std::uint16_t x, const std::uint16_t y, Color color)
        {
            if (x > _width || y > _height) {
                return;
            }
            color.clamp();
            grid[(x + y * _width) * 4] = color.ir();
            grid[(x + y * _width) * 4 + 1] = color.ig();
            grid[(x + y * _width) * 4 + 2] = color.ib();
            grid[(x + y * _width) * 4 + 3] = 255;
        }

        void clear()
        {
            std::memset(grid, 255, _width * _height * 4);
        }

        [[nodiscard]] Color getPixel(const std::uint16_t x, const std::uint16_t y) const
        {
            if (x > _width || y > _height) {
                return {};
            }
            return Color(
                static_cast<double>(grid[(x + y * _width) * 4]) / 255,
                static_cast<double>(grid[(x + y * _width) * 4 + 1]) / 255,
                static_cast<double>(grid[(x + y * _width) * 4 + 2]) / 255
            );
        }

        [[nodiscard]] std::uint16_t getWidth() const { return _width; }
        [[nodiscard]] std::uint16_t getHeight() const { return _height; }

        const std::uint8_t *getGrid() const { return grid; }

    private:
        std::uint16_t _width;
        std::uint16_t _height;

        std::uint8_t *grid;
    };

    inline std::ostream &operator<<(std::ostream &os, const Canva &canva)
    {
        const std::uint16_t width = canva.getWidth();
        const std::uint16_t height = canva.getHeight();

        os << "P3" << std::endl
            << width << ' ' << height << std::endl
            << "255" << std::endl;

        for (std::uint16_t y = 0; y < height; y++) {
            for (std::uint16_t x = 0; x < width; x++) {
                const Color c = canva.getPixel(x, y);
                os << static_cast<short>(c.ir()) << ' '
                   << static_cast<short>(c.ig()) << ' '
                   << static_cast<short>(c.ib());
                if (y - 1 == height && x - 1 == width) {
                    os << std::endl;
                } else {
                    os << ' ';
                }
            }
        }
        return os;
    }
}

#endif //CANVA_HPP