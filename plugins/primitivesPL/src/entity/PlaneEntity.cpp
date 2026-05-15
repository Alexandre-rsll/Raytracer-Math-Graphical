/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** PlaneEntity
*/

#include <cmath>

#include "entity/PlaneEntity.hpp"
#include "math/MathUtil.hpp"

namespace primitivesPL {

bool PlaneEntity::hit(const core::Ray &ray, const math::Interval &rayT, core::HitRecord &result) const noexcept
{
    const double denom = _normal.dot(ray.getDirection());

    if (std::abs(denom) < 1e-8)
        return false;

    const double t = (_d - _normal.dot(ray.getOrigin().toVector())) / denom;
    if (!rayT.surrounds(t))
        return false;
    result.t = t;
    result.point = ray.at(t);
    result.setFrontFace(ray, _normal);
    result.material = _materialPtr;
    const math::Vector3d up = (std::abs(_normal.getY()) < 0.9)
        ? math::Vector3d(0.0, 1.0, 0.0)
        : math::Vector3d(1.0, 0.0, 0.0);
    const math::Vector3d tangent = math::Vector3dUtil::normalized(_normal.cross(up));
    const math::Vector3d bitangent = _normal.cross(tangent);
    result.u = result.point.toVector().dot(tangent);
    result.v = result.point.toVector().dot(bitangent);
    return true;
}

math::AABB PlaneEntity::getAABB() const noexcept
{
    return math::AABB{
        .min = {-math::INFINITE, -math::INFINITE, -math::INFINITE},
        .max = { math::INFINITE, math::INFINITE, math::INFINITE}};
}

}
