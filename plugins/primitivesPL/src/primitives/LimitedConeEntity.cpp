/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** LimitedConeEntity
*/

#include "primitives/LimitedConeEntity.hpp"
#include "math/Vector3X.hpp"
#include <cmath>

namespace primitivePL {

bool LimitedConeEntity::intersectLocal(const core::Ray &ray, core::RayCollision &hit) const noexcept
{
    double ox = ray.getOrigin().getX(), oy = ray.getOrigin().getY(), oz = ray.getOrigin().getZ();
    double dx = ray.getDirection().getX(), dy = ray.getDirection().getY(), dz = ray.getDirection().getZ();

    double a = dx * dx + dz * dz - dy * dy;
    double b = 2.0 * (ox * dx + oz * dz - oy * dy);
    double c = ox * ox + oz * oz - oy * oy;

    double bestT = -1.0;
    math::Vector3d bestN;

    auto tryT = [&](double t) {
        if (t < 1e-8)
            return;
        double y = oy + t * dy;
        if (y < 0.0 || y > 1.0)
            return;
        if (bestT < 0.0 || t < bestT) {
            bestT = t;
            math::Point3d p = ray.at(t);
            bestN = math::Vector3dUtil::normalized({p.getX(), -y, p.getZ()});
        }
    };

    if (std::abs(a) < 1e-8) {
        if (std::abs(b) > 1e-8)
            tryT(-c / b);
    } else {
        double delta = b * b - 4.0 * a * c;
        if (delta >= 0.0) {
            double sqrtD = std::sqrt(delta);
            tryT((-b - sqrtD) / (2.0 * a));
            tryT((-b + sqrtD) / (2.0 * a));
        }
    }

    if (std::abs(dy) > 1e-8) {
        double t = (1.0 - oy) / dy;
        if (t > 1e-8) {
            math::Point3d p = ray.at(t);
            if (p.getX() * p.getX() + p.getZ() * p.getZ() <= 1.0 && (bestT < 0.0 || t < bestT)) {
                bestT = t;
                bestN = {0.0, 1.0, 0.0};
            }
        }
    }
    if (bestT < 0.0)
        return false;

    hit.t = bestT;
    hit.hitPoint = ray.at(bestT);
    hit.vecNormal = bestN;
    return true;
}

}
