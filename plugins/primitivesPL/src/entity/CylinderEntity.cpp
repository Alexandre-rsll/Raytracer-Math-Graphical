/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** CylinderEntity
*/

#include <cmath>

#include "entity/CylinderEntity.hpp"
#include "math/MathUtil.hpp"
#include "math/Vector3X.hpp"

namespace primitivesPL {

CylinderEntity::CylinderEntity(
    const math::Point3d &center,
    double radius,
    std::unique_ptr<core::MaterialAccesser> material,
    math::MatrixTransformation trans) noexcept
    : _radius(radius),
      _material(std::move(material)),
      _materialPtr(_material->ptr())
{
    _forwardTrans = math::MatrixTransformation::translation(center.toVector()) * trans;
    _invTrans = _forwardTrans.inverse();
    _normalMat = _invTrans.transposed();
}

bool CylinderEntity::hit(const core::Ray &ray, const math::Interval &rayT, core::HitRecord &result) const noexcept
{
    const core::Ray localRay = _invTrans.transformRay(ray);
    const double ox = localRay.getOrigin().getX();
    const double oz = localRay.getOrigin().getZ();
    const double dx = localRay.getDirection().getX();
    const double dz = localRay.getDirection().getZ();
    const double a = dx * dx + dz * dz;

    if (std::abs(a) < 1e-8)
        return false;

    const double b = 2.0 * (ox * dx + oz * dz);
    const double c = ox * ox + oz * oz - _radius * _radius;
    const double delta = b * b - 4.0 * a * c;

    if (delta < 0.0)
        return false;

    const double sqrtD = std::sqrt(delta);
    double t = (-b - sqrtD) / (2.0 * a);

    if (!rayT.surrounds(t)) {
        t = (-b + sqrtD) / (2.0 * a);
        if (!rayT.surrounds(t))
            return false;
    }
    const math::Point3d localHit = localRay.at(t);
    result.point = _forwardTrans.transformPoint(localHit);
    result.t = math::Vector3dUtil::length(result.point - ray.getOrigin());
    const math::Vector3d localNormal = math::Vector3dUtil::normalized({localHit.getX(), 0.0, localHit.getZ()});
    result.setFrontFace(ray, math::Vector3dUtil::normalized(_normalMat.transformVector(localNormal)));
    result.material = _materialPtr;
    result.u = (std::atan2(localHit.getZ(), localHit.getX()) + math::PI) / (2.0 * math::PI);
    result.v = localHit.getY();
    return true;
}

math::AABB CylinderEntity::getAABB() const noexcept
{
    return math::AABB{
        .min = {-math::INFINITE, -math::INFINITE, -math::INFINITE},
        .max = { math::INFINITE, math::INFINITE, math::INFINITE}};
}

}
