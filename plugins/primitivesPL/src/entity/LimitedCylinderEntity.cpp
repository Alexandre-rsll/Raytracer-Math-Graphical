/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** LimitedCylinderEntity
*/

#include <cmath>

#include "entity/LimitedCylinderEntity.hpp"

namespace primitivesPL {

bool LimitedCylinderEntity::hit(const core::Ray &ray, const math::Interval &rayT, core::HitRecord &result) const noexcept
{
    const double ox = ray.getOrigin().getX() - _baseCenter.getX();
    const double oy = ray.getOrigin().getY();
    const double oz = ray.getOrigin().getZ() - _baseCenter.getZ();
    const double dx = ray.getDirection().getX();
    const double dy = ray.getDirection().getY();
    const double dz = ray.getDirection().getZ();
    const double yMin = _baseCenter.getY();
    const double yMax = _baseCenter.getY() + _height;
    double bestT = -1.0;
    math::Vector3d bestN;
    const double a = dx * dx + dz * dz;

    if (std::abs(a) > 1e-8) {
        const double b = 2.0 * (ox * dx + oz * dz);
        const double c = ox * ox + oz * oz - _radius * _radius;
        const double delta = b * b - 4.0 * a * c;

        if (delta >= 0.0) {
            const double sqrtD = std::sqrt(delta);
            for (int sign : {-1, 1}) {
                const double t = (-b + sign * sqrtD) / (2.0 * a);
                if (!rayT.surrounds(t))
                    continue;
                const double y = oy + t * dy;
                if (y >= yMin && y <= yMax && (bestT < 0.0 || t < bestT)) {
                    bestT = t;
                    const math::Point3d p = ray.at(t);
                    bestN = math::Vector3dUtil::normalized(
                        {p.getX() - _baseCenter.getX(), 0.0, p.getZ() - _baseCenter.getZ()});
                }
            }
        }
    }
    if (std::abs(dy) > 1e-8) {
        for (double capY : {yMin, yMax}) {
            const double t = (capY - oy) / dy;
            if (!rayT.surrounds(t))
                continue;
            const math::Point3d p = ray.at(t);
            const double lx = p.getX() - _baseCenter.getX();
            const double lz = p.getZ() - _baseCenter.getZ();
            if (lx * lx + lz * lz <= _radius * _radius && (bestT < 0.0 || t < bestT)) {
                bestT = t;
                bestN = {0.0, capY > _baseCenter.getY() ? 1.0 : -1.0, 0.0};
            }
        }
    }
    if (bestT < 0.0)
        return false;
    result.t = bestT;
    result.point = ray.at(bestT);
    result.setFrontFace(ray, bestN);
    result.material = _materialPtr;
    return true;
}

math::AABB LimitedCylinderEntity::getAABB() const noexcept
{
    return math::AABB{
        .min = {_baseCenter.getX() - _radius, _baseCenter.getY(), _baseCenter.getZ() - _radius},
        .max = {_baseCenter.getX() + _radius, _baseCenter.getY() + _height, _baseCenter.getZ() + _radius}};
}

}
