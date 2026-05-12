/*
** EPITECH PROJECT, 2026
** bsOpenCL
** File description:
** Ray
*/

#ifndef RAY_HPP
    #define RAY_HPP

    #include "core/MaterialAccesser.hpp"
    #include "math/Point3X.hpp"

namespace core {

    class IMaterial;

    class Ray {
    public:
        explicit Ray(const math::Point3d &origin, const math::Vector3d &direction, const double contribution = 1.0)
        : _origin(origin), _direction(direction), _contribution(contribution) {}

        [[nodiscard]] const math::Point3d &getOrigin() const noexcept { return _origin; };
        [[nodiscard]] const math::Vector3d &getDirection() const noexcept { return _direction; };
        [[nodiscard]] double getContribution() const noexcept { return _contribution; };

        void setOrigin(const math::Point3d &origin) noexcept { _origin = origin; };
        void setDirection(const math::Vector3d &direction) noexcept { _direction = direction; };
        void setContribution(const double contribution) noexcept { _contribution = contribution; };

        [[nodiscard]] math::Point3d at(const double t) const noexcept { return  _origin + _direction * t; }
    private:
        math::Point3d _origin;
        math::Vector3d _direction;
        double _contribution;
    };

    struct RayCollision {
        math::Point3d hitPoint;
        math::Vector3d vecNormal;
        double t;
        bool isFrontFace;
        std::optional<std::reference_wrapper<MaterialAccesser>> materialAccesser;

        void setFrontFace(const Ray &ray, const math::Vector3d &outwardNormal) noexcept;
    };


}

#endif //RAY_HPP