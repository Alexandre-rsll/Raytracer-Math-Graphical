/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** Color
*/

#ifndef COLOR_HPP
    #define COLOR_HPP

    #include <algorithm>
    #include <cmath>
    #include <cstdint>
    #include <ostream>

namespace core {

    class Color {
    public:
        constexpr Color() noexcept : _r(0.0), _g(0.0), _b(0.0) {}
        constexpr Color(const double r, const double g, const double b) noexcept
        : _r(r), _g(g), _b(b) {}

        ~Color() noexcept = default;

        [[nodiscard]] constexpr double r() const noexcept { return _r; }
        [[nodiscard]] constexpr double g() const noexcept { return _g; }
        [[nodiscard]] constexpr double b() const noexcept { return _b; }

        void setR(const double r) noexcept { _r = r; }
        void setG(const double g) noexcept { _g = g; }
        void setB(const double b) noexcept { _b = b; }

        [[nodiscard]] Color operator+(const Color& other) const noexcept
        {
            return Color(_r + other._r, _g + other._g, _b + other._b);
        }

        [[nodiscard]] Color operator-(const Color& other) const noexcept
        {
            return Color(_r - other._r, _g - other._g, _b - other._b);
        }

        [[nodiscard]] Color operator*(const Color& other) const noexcept
        {
            return Color(_r * other._r, _g * other._g, _b * other._b);
        }

        [[nodiscard]] Color operator*(const double scalar) const noexcept
        {
            return Color(_r * scalar, _g * scalar, _b * scalar);
        }

        [[nodiscard]] Color operator/(const double scalar) const noexcept
        {
            return Color(_r / scalar, _g / scalar, _b / scalar);
        }

        Color& operator+=(const Color& other) noexcept
        {
            _r += other._r;
            _g += other._g;
            _b += other._b;
            return *this;
        }

        Color& operator*=(const double scalar) noexcept
        {
            _r *= scalar;
            _g *= scalar;
            _b *= scalar;
            return *this;
        }

        void clamp() noexcept
        {
            _r = std::clamp(_r, 0.0, 1.0);
            _g = std::clamp(_g, 0.0, 1.0);
            _b = std::clamp(_b, 0.0, 1.0);
        }

        void gammaCorrect(const double gamma = 2.0) noexcept
        {
            const double invGamma = 1.0 / gamma;
            _r = std::pow(_r, invGamma);
            _g = std::pow(_g, invGamma);
            _b = std::pow(_b, invGamma);
        }

        [[nodiscard]] std::uint8_t ir() const noexcept { return static_cast<std::uint8_t>(255.999 * _r); }
        [[nodiscard]] std::uint8_t ig() const noexcept { return static_cast<std::uint8_t>(255.999 * _g); }
        [[nodiscard]] std::uint8_t ib() const noexcept { return static_cast<std::uint8_t>(255.999 * _b); }

    private:
        double _r;
        double _g;
        double _b;
    };

    inline Color operator*(const double scalar, const Color& c) noexcept
    {
        return c * scalar;
    }

    inline std::ostream& operator<<(std::ostream& out, const Color& c)
    {
        return out << "Color{r=" << c.ir() << ", g=" << c.ig() << ", b=" << c.ib() << "}";
    }


}

#endif //COLOR_HPP