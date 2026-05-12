/*
** EPITECH PROJECT, 2026
** bsOpenCL
** File description:
** SphereEntity
*/

#include <cmath>

#include "entity/SphereEntity.hpp"

namespace primitivesPL {

    bool SphereEntity::hit(
        const core::Ray &ray,
        const math::Interval &rayT,
        core::RayCollision &result) const noexcept
    {
        const math::Point3d origin = ray.getOrigin();
        const math::Vector3d dir = ray.getDirection();
        const math::Vector3d oc = origin - _origin;

        const double a = dir.dot(dir);
        const double halfB = oc.dot(dir);
        const double c = oc.dot(oc) - _radius * _radius;

        const double discriminant = halfB * halfB - a * c;
        if (discriminant < 0.0)
            return false;

        const double sqrtD = std::sqrt(discriminant);

        double t = (-halfB - sqrtD) / a;
        if (!rayT.surrounds(t)) {
            t = (-halfB + sqrtD) / a;
            if (!rayT.surrounds(t))
                return false;
        }

        result.t = t;
        result.hitPoint = origin + dir * t;

        const math::Vector3d outwardNormal =
            (result.hitPoint - _origin) / _radius;

        result.setFrontFace(ray, outwardNormal);
        result.materialAccesser = std::ref(*_material);
        return true;
    }

}
