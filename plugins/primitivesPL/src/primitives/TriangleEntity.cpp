/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** TriangleEntity
*/

#include "primitives/TriangleEntity.hpp"
#include "math/Vector3X.hpp"
#include <cmath>

namespace primitivePL {

bool TriangleEntity::intersectLocal(const core::Ray &ray, core::RayCollision &hit) const noexcept
{
    math::Vector3d e1 = _b - _a;
    math::Vector3d e2 = _c - _a;
    const math::Vector3d &dir = ray.getDirection();

    math::Vector3d h = dir.cross(e2);
    double det = e1.dot(h);

    if (std::abs(det) < 1e-8)
        return false;

    double invDet = 1.0 / det;
    math::Vector3d s = ray.getOrigin() - _a;
    double u = invDet * s.dot(h);
    if (u < 0.0 || u > 1.0)
        return false;

    math::Vector3d q = s.cross(e1);
    double v = invDet * dir.dot(q);
    if (v < 0.0 || u + v > 1.0)
        return false;

    double t = invDet * e2.dot(q);
    if (t < 1e-8)
        return false;

    hit.t = t;
    hit.hitPoint = ray.at(t);
    hit.vecNormal = math::Vector3dUtil::normalized(e1.cross(e2));
    return true;
}

}
