/*
** EPITECH PROJECT, 2026
** bsOpenCL
** File description:
** SphereEntity
*/

#include <cmath>

#include "entity/SphereEntity.hpp"
#include "math/MathUtil.hpp"

namespace primitivesPL {

    bool SphereEntity::hit(
        const core::Ray &ray,
        const math::Interval &rayT,
        core::HitRecord &result) const noexcept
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
        result.point = origin + dir * t;

        const math::Vector3d outwardNormal =
            (result.point - _origin) / _radius;

        result.setFrontFace(ray, outwardNormal);
        result.material = _materialPtr;
        const double theta = std::acos(-outwardNormal.getY());
        const double phi = std::atan2(-outwardNormal.getZ(), outwardNormal.getX()) + math::PI;
        result.u = phi / (2.0 * math::PI);
        result.v = theta / math::PI;
        return true;
    }

    math::AABB SphereEntity::getAABB() const noexcept
    {
        return math::AABB {
            .min = _origin - _radius,
            .max = _origin + _radius
        };
    }
}
