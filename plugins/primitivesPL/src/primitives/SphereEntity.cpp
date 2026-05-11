/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** SphereEntity
*/

#include "primitives/SphereEntity.hpp"
#include "math/Vector3X.hpp"
#include <cmath>

namespace primitivePL {

bool SphereEntity::intersectLocal(const core::Ray &ray, core::RayCollision &hit) const noexcept
{
    const math::Vector3d oc = ray.getOrigin().toVector();
    const math::Vector3d &d = ray.getDirection();

    double a = d.dot(d);
    double b = 2.0 * oc.dot(d);
    double c = oc.dot(oc) - 1.0;

    double delta = b * b - 4.0 * a * c;
    if (delta < 0.0)
        return false;

    double sqrtD = std::sqrt(delta);
    double t = (-b - sqrtD) / (2.0 * a);
    if (t < 1e-8) {
        t = (-b + sqrtD) / (2.0 * a);
    }
    if (t < 1e-8)
        return false;

    hit.t = t;
    hit.hitPoint = ray.at(t);
    hit.vecNormal = math::Vector3dUtil::normalized(hit.hitPoint.toVector());
    return true;
}

}
