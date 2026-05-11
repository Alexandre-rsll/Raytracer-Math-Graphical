/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** PlaneEntity
*/

#include "primitives/PlaneEntity.hpp"
#include <cmath>

namespace primitivePL {

bool PlaneEntity::intersectLocal(const core::Ray &ray, core::RayCollision &hit) const noexcept
{
    double dy = ray.getDirection().getY();

    if (std::abs(dy) < 1e-8)
        return false;

    double t = -ray.getOrigin().getY() / dy;
    if (t < 1e-8)
        return false;

    hit.t = t;
    hit.hitPoint = ray.at(t);
    hit.vecNormal = {0.0, 1.0, 0.0};
    return true;
}

}
