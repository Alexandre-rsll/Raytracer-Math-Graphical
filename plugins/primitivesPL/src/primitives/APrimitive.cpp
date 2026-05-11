/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** APrimitive
*/

#include "primitives/APrimitive.hpp"
#include "math/Vector3X.hpp"

namespace primitivePL {

void APrimitive::setTransform(const math::Mat4 &M) noexcept
{
    _M = M;
    _invM = M.inverse();
}

bool APrimitive::hit(const core::Ray &rayWorld, const math::Interval &interval, core::RayCollision &result) const noexcept
{
    math::Point3d localOrigin = _invM.transformPoint(rayWorld.getOrigin());
    math::Vector3d localDir = _invM.transformDir(rayWorld.getDirection());
    core::Ray localRay(localOrigin, localDir);
    core::RayCollision localHit;

    if (!intersectLocal(localRay, localHit))
        return false;

    math::Point3d worldPos = _M.transformPoint(localHit.hitPoint);
    math::Vector3d worldNormal = _invM.transpose().transformDir(localHit.vecNormal);
    worldNormal = math::Vector3dUtil::normalized(worldNormal);

    double t = math::Vector3dUtil::length(worldPos - rayWorld.getOrigin());
    if (!interval.surrounds(t))
        return false;

    result.hitPoint = worldPos;
    result.t = t;
    result.setFrontFace(rayWorld, worldNormal);
    return true;
}

}
