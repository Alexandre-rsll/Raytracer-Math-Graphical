/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** LimitedConeEntity
*/

#include <cmath>

#include "entity/LimitedConeEntity.hpp"

namespace primitivesPL {

bool LimitedConeEntity::hit(const core::Ray &ray, const math::Interval &rayT, core::HitRecord &result) const noexcept
{
    const double k = _radius / _height;
    const double k2 = k * k;
    const double ox = ray.getOrigin().getX() - _apex.getX();
    const double oy = ray.getOrigin().getY() - _apex.getY();
    const double oz = ray.getOrigin().getZ() - _apex.getZ();
    const double dx = ray.getDirection().getX();
    const double dy = ray.getDirection().getY();
    const double dz = ray.getDirection().getZ();
    const double yBase = _apex.getY() + _height;
    const double a = dx * dx + dz * dz - k2 * dy * dy;
    const double b = 2.0 * (ox * dx + oz * dz - k2 * oy * dy);
    const double c = ox * ox + oz * oz - k2 * oy * oy;
    double bestT = -1.0;
    math::Vector3d bestN;

    auto tryT = [&](double t) {
        if (!rayT.surrounds(t))
            return;
        const double y = ray.getOrigin().getY() + t * dy;
        if (y < _apex.getY() || y > yBase)
            return;
        if (bestT < 0.0 || t < bestT) {
            bestT = t;
            const math::Point3d p = ray.at(t);
            const double lx = p.getX() - _apex.getX();
            const double ly = p.getY() - _apex.getY();
            const double lz = p.getZ() - _apex.getZ();
            bestN = math::Vector3dUtil::normalized({lx, -k2 * ly, lz});
        }
    };

    if (std::abs(a) < 1e-8) {
        if (std::abs(b) > 1e-8) tryT(-c / b);
    } else {
        const double delta = b * b - 4.0 * a * c;
        if (delta >= 0.0) {
            const double sqrtD = std::sqrt(delta);
            tryT((-b - sqrtD) / (2.0 * a));
            tryT((-b + sqrtD) / (2.0 * a));
        }
    }

    if (std::abs(dy) > 1e-8) {
        const double t = (yBase - ray.getOrigin().getY()) / dy;
        if (rayT.surrounds(t)) {
            const math::Point3d p = ray.at(t);
            const double lx = p.getX() - _apex.getX();
            const double lz = p.getZ() - _apex.getZ();
            if (lx * lx + lz * lz <= _radius * _radius && (bestT < 0.0 || t < bestT)) {
                bestT = t;
                bestN = {0.0, 1.0, 0.0};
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

math::AABB LimitedConeEntity::getAABB() const noexcept
{
    const double yTop = _apex.getY() + _height;
    return math::AABB{
        .min = {_apex.getX() - _radius, _apex.getY(), _apex.getZ() - _radius},
        .max = {_apex.getX() + _radius, yTop, _apex.getZ() + _radius}};
}

}
