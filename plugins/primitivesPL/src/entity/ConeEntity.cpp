/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** ConeEntity
*/

#include <cmath>

#include "entity/ConeEntity.hpp"
#include "math/MathUtil.hpp"

namespace primitivesPL {

bool ConeEntity::hit(const core::Ray &ray, const math::Interval &rayT, core::HitRecord &result) const noexcept
{
    const double ox = ray.getOrigin().getX() - _apex.getX();
    const double oy = ray.getOrigin().getY() - _apex.getY();
    const double oz = ray.getOrigin().getZ() - _apex.getZ();
    const double dx = ray.getDirection().getX();
    const double dy = ray.getDirection().getY();
    const double dz = ray.getDirection().getZ();
    const double a = dx * dx + dz * dz - dy * dy;
    const double b = 2.0 * (ox * dx + oz * dz - oy * dy);
    const double c = ox * ox + oz * oz - oy * oy;
    double t;

    if (std::abs(a) < 1e-8) {
        if (std::abs(b) < 1e-8)
            return false;
        t = -c / (2.0 * b);
        if (!rayT.surrounds(t))
            return false;
    } else {
        const double delta = b * b - 4.0 * a * c;
        if (delta < 0.0)
            return false;
        const double sqrtD = std::sqrt(delta);
        t = (-b - sqrtD) / (2.0 * a);
        if (!rayT.surrounds(t)) {
            t = (-b + sqrtD) / (2.0 * a);
            if (!rayT.surrounds(t))
                return false;
        }
    }
    result.t = t;
    result.point = ray.at(t);
    const double lx = result.point.getX() - _apex.getX();
    const double ly = result.point.getY() - _apex.getY();
    const double lz = result.point.getZ() - _apex.getZ();
    const math::Vector3d outwardNormal = math::Vector3dUtil::normalized({lx, -ly, lz});
    result.setFrontFace(ray, outwardNormal);
    result.material = _materialPtr;
    return true;
}

math::AABB ConeEntity::getAABB() const noexcept
{
    return math::AABB{
        .min = {-math::INFINITE, -math::INFINITE, -math::INFINITE},
        .max = { math::INFINITE, math::INFINITE, math::INFINITE}};
}

}
