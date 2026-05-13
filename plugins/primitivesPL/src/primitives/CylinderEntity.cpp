/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** CylinderEntity
*/

#include "primitives/CylinderEntity.hpp"
#include "math/Vector3X.hpp"
#include <cmath>

namespace primitivePL {

bool CylinderEntity::intersectLocal(const core::Ray &ray, core::RayCollision &hit) const noexcept
{
    double ox = ray.getOrigin().getX(), oz = ray.getOrigin().getZ();
    double dx = ray.getDirection().getX(), dz = ray.getDirection().getZ();

    double a = dx * dx + dz * dz;
    if (std::abs(a) < 1e-8)
        return false;

    double b = 2.0 * (ox * dx + oz * dz);
    double c = ox * ox + oz * oz - 1.0;

    double delta = b * b - 4.0 * a * c;
    if (delta < 0.0)
        return false;

    double sqrtD = std::sqrt(delta);
    double t = (-b - sqrtD) / (2.0 * a);
    if (t < 1e-8) t = (-b + sqrtD) / (2.0 * a);
    if (t < 1e-8)
        return false;

    hit.t = t;
    hit.hitPoint = ray.at(t);
    hit.vecNormal = math::Vector3dUtil::normalized({hit.hitPoint.getX(), 0.0, hit.hitPoint.getZ()});
    return true;
}

}
