/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** LimitedCylinderEntity
*/

#include "primitives/LimitedCylinderEntity.hpp"
#include "math/Vector3X.hpp"
#include <cmath>

namespace primitivePL {

bool LimitedCylinderEntity::intersectLocal(const core::Ray &ray, core::RayCollision &hit) const noexcept
{
    double ox = ray.getOrigin().getX(), oy = ray.getOrigin().getY(), oz = ray.getOrigin().getZ();
    double dx = ray.getDirection().getX(), dy = ray.getDirection().getY(), dz = ray.getDirection().getZ();

    double bestT = -1.0;
    math::Vector3d bestN;

    double a = dx * dx + dz * dz;
    if (std::abs(a) > 1e-8) {
        double b = 2.0 * (ox * dx + oz * dz);
        double c = ox * ox + oz * oz - 1.0;
        double delta = b * b - 4.0 * a * c;
        if (delta >= 0.0) {
            double sqrtD = std::sqrt(delta);
            for (int sign : {-1, 1}) {
                double t = (-b + sign * sqrtD) / (2.0 * a);
                if (t < 1e-8)
                    continue;
                double y = oy + t * dy;
                if (y >= -1.0 && y <= 1.0 && (bestT < 0.0 || t < bestT)) {
                    bestT = t;
                    math::Point3d p = ray.at(t);
                    bestN = math::Vector3dUtil::normalized({p.getX(), 0.0, p.getZ()});
                }
            }
        }
    }

    if (std::abs(dy) > 1e-8) {
        for (double capY : {-1.0, 1.0}) {
            double t = (capY - oy) / dy;
            if (t < 1e-8)
                continue;
            math::Point3d p = ray.at(t);
            if (p.getX() * p.getX() + p.getZ() * p.getZ() <= 1.0 && (bestT < 0.0 || t < bestT)) {
                bestT = t;
                bestN = {0.0, capY > 0.0 ? 1.0 : -1.0, 0.0};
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
