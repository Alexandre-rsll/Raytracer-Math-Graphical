/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** Point3X
*/

#ifndef POINT3X_HPP_
    #define POINT3X_HPP_

    #include <ostream>
    #include "Vector3X.hpp"

namespace math {

    template<typename T>
    class Point3X {
    public:
        static_assert(std::is_arithmetic_v<T>, "Point3X<T> requires an arithmetic type");

        using value_type = T;

        constexpr Point3X() noexcept = default;

        constexpr Point3X(T x, T y, T z) noexcept
            : _x(x), _y(y), _z(z)
        {
        }

        ~Point3X() noexcept = default;

        [[nodiscard]] constexpr T getX() const noexcept { return _x; }
        [[nodiscard]] constexpr T getY() const noexcept { return _y; }
        [[nodiscard]] constexpr T getZ() const noexcept { return _z; }

        constexpr void setX(T x) noexcept { _x = x; }
        constexpr void setY(T y) noexcept { _y = y; }
        constexpr void setZ(T z) noexcept { _z = z; }

        [[nodiscard]] constexpr Vector3X<T> toVector() const noexcept
        {
            return {_x, _y, _z};
        }

        [[nodiscard]] constexpr Point3X operator+(const Vector3X<T> &vector) const noexcept
        {
            return {
                _x + vector.getX(),
                _y + vector.getY(),
                _z + vector.getZ()
            };
        }

        [[nodiscard]] constexpr Point3X operator+(const T t) const noexcept
        {
            return {
                _x + t,
                _y + t,
                _z + t
            };
        }

        [[nodiscard]] constexpr Point3X operator-(const Vector3X<T> &vector) const noexcept
        {
            return {
                _x - vector.getX(),
                _y - vector.getY(),
                _z - vector.getZ()
            };
        }

        [[nodiscard]] constexpr Point3X operator-(const T t) const noexcept
        {
            return {
                _x - t,
                _y - t,
                _z - t
            };
        }

        [[nodiscard]] constexpr Vector3X<T> operator-(const Point3X &other) const noexcept
        {
            return {
                _x - other._x,
                _y - other._y,
                _z - other._z
            };
        }

        constexpr Point3X &operator+=(const Vector3X<T> &vector) noexcept
        {
            _x += vector.getX();
            _y += vector.getY();
            _z += vector.getZ();
            return *this;
        }

        constexpr Point3X &operator-=(const Vector3X<T> &vector) noexcept
        {
            _x -= vector.getX();
            _y -= vector.getY();
            _z -= vector.getZ();
            return *this;
        }

    private:
        T _x{};
        T _y{};
        T _z{};
    };

    template<typename T>
    [[nodiscard]] constexpr Point3X<T> Vector3X<T>::toPoint() const noexcept
    {
        return {getX(), getY(), getZ()};
    }

    template<typename T>
    inline std::ostream &operator<<(std::ostream &out, const Point3X<T> &p)
    {
        return out << "Point3X{x=" << p.getX()
                   << ", y=" << p.getY()
                   << ", z=" << p.getZ()
                   << "}";
    }

    using Point3d = Point3X<double>;
    using Point3i = Point3X<int>;
    using Point3u = Point3X<unsigned int>;

}

#endif // POINT3X_HPP_