/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** TriangleEntity
*/

#include <cmath>
#include <algorithm>

#include "entity/TriangleEntity.hpp"

namespace primitivesPL {

bool TriangleEntity::hit(const core::Ray &ray, const math::Interval &rayT, core::HitRecord &result) const noexcept
{
    const math::Vector3d e1 = _b - _a;
    const math::Vector3d e2 = _c - _a;
    const math::Vector3d h = ray.getDirection().cross(e2);
    const double det = e1.dot(h);

    if (std::abs(det) < 1e-8)
        return false;
    const double invDet = 1.0 / det;
    const math::Vector3d s = ray.getOrigin() - _a;
    const double u = invDet * s.dot(h);

    if (u < 0.0 || u > 1.0)
        return false;
    const math::Vector3d q = s.cross(e1);
    const double v = invDet * ray.getDirection().dot(q);

    if (v < 0.0 || u + v > 1.0)
        return false;
    const double t = invDet * e2.dot(q);

    if (!rayT.surrounds(t))
        return false;
    result.t = t;
    result.point = ray.at(t);
    result.u = u;
    result.v = v;
    const math::Vector3d outwardNormal = math::Vector3dUtil::normalized(e1.cross(e2));
    result.setFrontFace(ray, outwardNormal);
    result.material = _materialPtr;
    return true;
}

math::AABB TriangleEntity::getAABB() const noexcept
{
    constexpr double PAD = 1e-4;
    return math::AABB{
        .min = {std::min({_a.getX(), _b.getX(), _c.getX()}) - PAD,
                std::min({_a.getY(), _b.getY(), _c.getY()}) - PAD,
                std::min({_a.getZ(), _b.getZ(), _c.getZ()}) - PAD},
        .max = {std::max({_a.getX(), _b.getX(), _c.getX()}) + PAD,
                std::max({_a.getY(), _b.getY(), _c.getY()}) + PAD,
                std::max({_a.getZ(), _b.getZ(), _c.getZ()}) + PAD}};
}

}
