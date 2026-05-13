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
    return true;
}

math::AABB PlaneEntity::getAABB() const noexcept
{
    return math::AABB{
        .min = {-math::INFINITE, -math::INFINITE, -math::INFINITE},
        .max = { math::INFINITE, math::INFINITE, math::INFINITE}};
}

}
