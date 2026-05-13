/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** Vector3X
*/

#ifndef VECTOR3X_HPP_
    #define VECTOR3X_HPP_

    #include <cmath>
    #include <ostream>
    #include <type_traits>

namespace math {

    template<typename T>
    class Point3X;

    template<typename T>
    class Vector3X {
    public:
        static_assert(std::is_arithmetic_v<T>, "Vector3X<T> requires an arithmetic type");

        using value_type = T;

        constexpr Vector3X() noexcept = default;

        constexpr Vector3X(T x, T y, T z) noexcept
            : _x(x), _y(y), _z(z)
        {
        }

        ~Vector3X() noexcept = default;

        [[nodiscard]] constexpr T getX() const noexcept { return _x; }
        [[nodiscard]] constexpr T getY() const noexcept { return _y; }
        [[nodiscard]] constexpr T getZ() const noexcept { return _z; }

        constexpr void setX(T x) noexcept { _x = x; }
        constexpr void setY(T y) noexcept { _y = y; }
        constexpr void setZ(T z) noexcept { _z = z; }

        [[nodiscard]] constexpr Point3X<T> toPoint() const noexcept;

        [[nodiscard]] constexpr Vector3X operator+(const Vector3X &other) const noexcept
        {
            return {_x + other._x, _y + other._y, _z + other._z};
        }

        [[nodiscard]] constexpr Vector3X operator-(const Vector3X &other) const noexcept
        {
            return {_x - other._x, _y - other._y, _z - other._z};
        }

        [[nodiscard]] constexpr Vector3X operator-() const noexcept
        {
            return {-_x, -_y, -_z};
        }

        [[nodiscard]] constexpr Vector3X operator*(T scalar) const noexcept
        {
            return {_x * scalar, _y * scalar, _z * scalar};
        }

        [[nodiscard]] constexpr Vector3X operator/(T scalar) const noexcept
        {
            return {_x / scalar, _y / scalar, _z / scalar};
        }

        constexpr Vector3X &operator+=(const Vector3X &other) noexcept
        {
            _x += other._x;
            _y += other._y;
            _z += other._z;
            return *this;
        }

        constexpr Vector3X &operator-=(const Vector3X &other) noexcept
        {
            _x -= other._x;
            _y -= other._y;
            _z -= other._z;
            return *this;
        }

        constexpr Vector3X &operator*=(T scalar) noexcept
        {
            _x *= scalar;
            _y *= scalar;
            _z *= scalar;
            return *this;
        }

        constexpr Vector3X &operator/=(T scalar) noexcept
        {
            _x /= scalar;
            _y /= scalar;
            _z /= scalar;
            return *this;
        }

        [[nodiscard]] double dot(const Vector3X &other) const noexcept
        {
            return _x * other._x + _y * other._y + _z * other._z;
        }

        [[nodiscard]] Vector3X cross(const Vector3X &other) const noexcept
        {
            return Vector3X(
                _y * other._z - _z * other._y,
                _z * other._x - _x * other._z,
                _x * other._y - _y * other._x
            );
        }

    private:
        T _x{};
        T _y{};
        T _z{};
    };

    template<typename T>
    [[nodiscard]] constexpr Vector3X<T> operator*(T scalar, const Vector3X<T> &vector) noexcept
    {
        return vector * scalar;
    }

    template<typename T>
    inline std::ostream &operator<<(std::ostream &out, const Vector3X<T> &v)
    {
        return out << "Vector3X{x=" << v.getX()
                   << ", y=" << v.getY()
                   << ", z=" << v.getZ()
                   << "}";
    }

    using Vector3d = Vector3X<double>;
    using Vector3i = Vector3X<int>;
    using Vector3u = Vector3X<unsigned int>;

    class Vector3dUtil {
    public:
        Vector3dUtil() = delete;
        ~Vector3dUtil() = default;


        [[nodiscard]]
        static constexpr double length(const Vector3d &vec) noexcept
        {
            return std::sqrt(lengthSquared(vec));
        }

        [[nodiscard]]
        static constexpr double lengthSquared(const Vector3d &vec) noexcept
        {
            return vec.getX() * vec.getX() + vec.getY() * vec.getY() + vec.getZ() * vec.getZ();
        }

        [[nodiscard]]
        constexpr static Vector3d normalized(const Vector3d &vec) noexcept
        {

            const double len = length(vec);

            if (len <= 1e-8)
                return {0, 0, 0};

            return vec / len;
        }

        [[nodiscard]]
        constexpr static bool isNearZero(const Vector3d &v) noexcept
        {
            constexpr double eps = 1e-8;

            return std::fabs(v.getX()) < eps
                && std::fabs(v.getY()) < eps
                && std::fabs(v.getZ()) < eps;
        }
    };

}

#endif // VECTOR3X_HPP_
