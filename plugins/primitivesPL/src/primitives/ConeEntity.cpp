/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** ConeEntity
*/

#include "primitives/ConeEntity.hpp"
#include "math/Vector3X.hpp"
#include <cmath>

namespace primitivePL {

bool ConeEntity::intersectLocal(const core::Ray &ray, core::RayCollision &hit) const noexcept
{
    double ox = ray.getOrigin().getX(), oy = ray.getOrigin().getY(), oz = ray.getOrigin().getZ();
    double dx = ray.getDirection().getX(), dy = ray.getDirection().getY(), dz = ray.getDirection().getZ();

    double a = dx * dx + dz * dz - dy * dy;
    double b = 2.0 * (ox * dx + oz * dz - oy * dy);
    double c = ox * ox + oz * oz - oy * oy;

    double t;
    if (std::abs(a) < 1e-8) {
        if (std::abs(b) < 1e-8)
            return false;
        t = -c / (2.0 * b);
        if (t < 1e-8)
            return false;
    } else {
        double delta = b * b - 4.0 * a * c;
        if (delta < 0.0)
            return false;
        double sqrtD = std::sqrt(delta);
        t = (-b - sqrtD) / (2.0 * a);
        if (t < 1e-8) t = (-b + sqrtD) / (2.0 * a);
        if (t < 1e-8)
            return false;
    }

    hit.t = t;
    hit.hitPoint = ray.at(t);
    double x = hit.hitPoint.getX(), y = hit.hitPoint.getY(), z = hit.hitPoint.getZ();
    hit.vecNormal = math::Vector3dUtil::normalized({x, -y, z});
    return true;
}

}
