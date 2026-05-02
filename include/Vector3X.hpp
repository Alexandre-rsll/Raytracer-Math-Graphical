/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** Vector3X
*/

#ifndef VECTOR3X_HPP
    #define VECTOR3X_HPP

    #include <iosfwd>

namespace raytracer {

    template<typename T>
    class Vector3X {
    public:
        Vector3X(T x, T y, T z) noexcept : _x(x), _y(y), _z(z) { }
        Vector3X() noexcept : _x(0), _y(0), _z(0) { }
        ~Vector3X() noexcept = default;

        [[nodiscard]] inline T getX() const noexcept { return _x; };
        [[nodiscard]] inline T getY() const noexcept { return _y; };
        [[nodiscard]] inline T getZ() const noexcept { return _z; };

        inline void setX(T x) noexcept { _x = x; }
        inline void setY(T y) noexcept { _y = y; }
        inline void setZ(T z) noexcept { _z = z; }

        [[nodiscard]] inline Vector3X operator+(const Vector3X &other) const noexcept
        {
            return Vector3D(_x + other._x, _y + other._y, _z + other._z);
        }

        [[nodiscard]] inline Vector3X operator-(const Vector3X &other) const noexcept
        {
            return Vector3D(_x - other._x, _y - other._y, _z - other._z);
        }

        [[nodiscard]] inline Vector3X operator-() const noexcept
        {
            return Vector3D(-_x, -_y, -_z);
        }

        [[nodiscard]] inline Vector3X operator/(T divisor) const noexcept
        {
            return Vector3D(_x / divisor, _y / divisor, _z / divisor);
        }

        [[nodiscard]] inline Vector3X operator*(T multiplier) const noexcept
        {
            return Vector3D(_x * multiplier, _y * multiplier, _z * multiplier);
        }

        inline Vector3X &operator+=(const Vector3X &other) noexcept
        {
            _x += other._x;
            _y += other._y;
            _z += other._z;
            return *this;
        }

        inline Vector3X &operator-=(const Vector3X &other) noexcept
        {
            _x -= other._x;
            _y -= other._y;
            _z -= other._z;
            return *this;
        }

        inline Vector3X &operator/=(T divisor) noexcept
        {
            _x /= divisor;
            _y /= divisor;
            _z /= divisor;
            return *this;
        }

        inline Vector3X &operator*=(T multiplier) noexcept
        {
            _x *= multiplier;
            _y *= multiplier;
            _z *= multiplier;
            return *this;
        }

    private:
        T _x;
        T _y;
        T _z;
    };

    using Vector3d = Vector3X<double>;
    using Vector3i = Vector3X<int>;
    using Vector3u = Vector3X<unsigned int>;

    inline std::ostream &operator<<(std::ostream &out, const Vector3i &v)
    {
        return out << "Vector3i{x=" << v.getX() << ", y=" << v.getY() << ", z=" << v.getZ() << "}";
    }

    inline std::ostream &operator<<(std::ostream &out, const Vector3d &v)
    {
        return out << "Vector3d{x=" << v.getX() << ", y=" << v.getY() << ", z=" << v.getZ() << "}";
    }

    inline std::ostream &operator<<(std::ostream &out, const Vector3u &v)
    {
        return out << "Vector3u{x=" << v.getX() << ", y=" << v.getY() << ", z=" << v.getZ() << "}";
    }

};

#endif //VECTOR3X_HPP