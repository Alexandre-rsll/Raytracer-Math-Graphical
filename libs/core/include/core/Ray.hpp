/*
** EPITECH PROJECT, 2026
** bsOpenCL
** File description:
** Ray
*/

#ifndef RAY_HPP
    #define RAY_HPP

    #include "math/Point3X.hpp"

namespace core {

    class IMaterial;

    class Ray {
    public:
        explicit Ray() = default;
        explicit Ray(const math::Point3d &origin, const math::Vector3d &direction)
        : _origin(origin), _direction(direction) {}

        [[nodiscard]] const math::Point3d &getOrigin() const noexcept { return _origin; };
        [[nodiscard]] const math::Vector3d &getDirection() const noexcept { return _direction; };

        void setOrigin(const math::Point3d &origin) noexcept { _origin = origin; };
        void setDirection(const math::Vector3d &direction) noexcept { _direction = direction; };

        [[nodiscard]] math::Point3d at(const double t) const noexcept { return  _origin + _direction * t; }
    private:
        math::Point3d _origin;
        math::Vector3d _direction;
    };

    struct HitRecord {
        math::Point3d point;
        math::Vector3d normal;
        double t;
        bool frontFace;
        const IMaterial *material;
        double u = 0.0;
        double v = 0.0;

        void setFrontFace(const Ray &ray, const math::Vector3d &outwardNormal) noexcept;
    };


}

#endif //RAY_HPP