/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** ConeEntity
*/

#include <cmath>

#include "entity/ConeEntity.hpp"
#include "math/MathUtil.hpp"

namespace primitivesPL {

ConeEntity::ConeEntity(
    const math::Point3d &apex,
    std::unique_ptr<core::MaterialAccesser> material,
    math::MatrixTransformation trans) noexcept
    : _material(std::move(material)),
      _materialPtr(_material->ptr())
{
    _forwardTrans = math::MatrixTransformation::translation(apex.toVector()) * trans;
    _invTrans = _forwardTrans.inverse();
    _normalMat = _invTrans.transposed();
}

bool ConeEntity::hit(const core::Ray &ray, const math::Interval &rayT, core::HitRecord &result) const noexcept
{
    const core::Ray localRay = _invTrans.transformRay(ray);
    const double ox = localRay.getOrigin().getX();
    const double oy = localRay.getOrigin().getY();
    const double oz = localRay.getOrigin().getZ();
    const double dx = localRay.getDirection().getX();
    const double dy = localRay.getDirection().getY();
    const double dz = localRay.getDirection().getZ();
    const double a = dx * dx + dz * dz - dy * dy;
    const double b = 2.0 * (ox * dx + oz * dz - oy * dy);
    const double c = ox * ox + oz * oz - oy * oy;
    double t;

    if (std::abs(a) < 1e-8) {
        if (std::abs(b) < 1e-8)
            return false;
        t = -c / (2.0 * b);
        if (!rayT.surrounds(t))
            return false;
    } else {
        const double delta = b * b - 4.0 * a * c;
        if (delta < 0.0)
            return false;
        const double sqrtD = std::sqrt(delta);
        t = (-b - sqrtD) / (2.0 * a);
        if (!rayT.surrounds(t)) {
            t = (-b + sqrtD) / (2.0 * a);
            if (!rayT.surrounds(t))
                return false;
        }
    }
    const math::Point3d localHit = localRay.at(t);
    result.point = _forwardTrans.transformPoint(localHit);
    result.t = math::Vector3dUtil::length(result.point - ray.getOrigin());
    const math::Vector3d localNormal = math::Vector3dUtil::normalized(
        {localHit.getX(), -localHit.getY(), localHit.getZ()});
    result.setFrontFace(ray, math::Vector3dUtil::normalized(_normalMat.transformVector(localNormal)));
    result.material = _materialPtr;
    result.u = (std::atan2(localHit.getZ(), localHit.getX()) + math::PI) / (2.0 * math::PI);
    result.v = localHit.getY();
    return true;
}

math::AABB ConeEntity::getAABB() const noexcept
{
    return math::AABB{
        .min = {-math::INFINITE, -math::INFINITE, -math::INFINITE},
        .max = { math::INFINITE, math::INFINITE, math::INFINITE}};
}

}
