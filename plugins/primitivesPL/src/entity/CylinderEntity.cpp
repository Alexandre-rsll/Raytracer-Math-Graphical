/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** CylinderEntity
*/

#include <cmath>

#include "entity/CylinderEntity.hpp"
#include "math/MathUtil.hpp"

namespace primitivesPL {

bool CylinderEntity::hit(const core::Ray &ray, const math::Interval &rayT, core::HitRecord &result) const noexcept
{
    const double ox = ray.getOrigin().getX() - _center.getX();
    const double oz = ray.getOrigin().getZ() - _center.getZ();
    const double dx = ray.getDirection().getX();
    const double dz = ray.getDirection().getZ();
    const double a = dx * dx + dz * dz;

    if (std::abs(a) < 1e-8)
        return false;

    const double b = 2.0 * (ox * dx + oz * dz);
    const double c = ox * ox + oz * oz - _radius * _radius;
    const double delta = b * b - 4.0 * a * c;

    if (delta < 0.0)
        return false;

    const double sqrtD = std::sqrt(delta);
    double t = (-b - sqrtD) / (2.0 * a);

    if (!rayT.surrounds(t)) {
        t = (-b + sqrtD) / (2.0 * a);
        if (!rayT.surrounds(t))
            return false;
    }
    result.t = t;
    result.point = ray.at(t);
    const math::Vector3d outwardNormal = math::Vector3dUtil::normalized(
        {result.point.getX() - _center.getX(), 0.0, result.point.getZ() - _center.getZ()});
    result.setFrontFace(ray, outwardNormal);
    result.material = _materialPtr;
    return true;
}

math::AABB CylinderEntity::getAABB() const noexcept
{
    return math::AABB{
        .min = {_center.getX() - _radius, -math::INFINITE, _center.getZ() - _radius},
        .max = {_center.getX() + _radius, math::INFINITE, _center.getZ() + _radius}};
}

}
