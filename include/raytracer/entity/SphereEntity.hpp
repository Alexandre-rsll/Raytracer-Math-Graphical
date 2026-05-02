/*
** EPITECH PROJECT, 2026
** bsOpenCL
** File description:
** SphereEntity
*/

#ifndef SPHEREENTITY_HPP
    #define SPHEREENTITY_HPP

    #include "raytracer/IEntity.hpp"

namespace raytracer {

    class SphereEntity : IEntity {
    public:
        explicit SphereEntity(const math::Point3d &origin, const double radius) noexcept : _origin(origin), _radius(radius) {};
        ~SphereEntity() override = default;

        bool hit(const Ray &ray, const math::Interval &rayT, RayCollision &result) const noexcept override;

    private:
        math::Point3d _origin;
        double _radius;
    };

}

#endif //SPHEREENTITY_HPP
