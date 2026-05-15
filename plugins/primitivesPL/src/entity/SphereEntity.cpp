/*
** EPITECH PROJECT, 2026
** bsOpenCL
** File description:
** SphereEntity
*/

#include <cmath>

#include "entity/SphereEntity.hpp"
#include "math/MathUtil.hpp"

namespace primitivesPL {

SphereEntity::SphereEntity(
    const math::Point3d &origin,
    double radius,
    std::unique_ptr<core::MaterialAccesser> material,
    math::MatrixTransformation trans) noexcept
    : _radius(radius),
      _material(std::move(material)),
      _materialPtr(_material->ptr())
{
    _forwardTrans = math::MatrixTransformation::translation(origin.toVector()) * trans;
    _invTrans = _forwardTrans.inverse();
    _normalMat = _invTrans.transposed();
}

bool SphereEntity::hit(const core::Ray &ray, const math::Interval &rayT, core::HitRecord &result) const noexcept
{
    const core::Ray localRay = _invTrans.transformRay(ray);
    const math::Vector3d oc = localRay.getOrigin().toVector();
    const math::Vector3d dir = localRay.getDirection();
    const double a = dir.dot(dir);
    const double halfB = oc.dot(dir);
    const double c = oc.dot(oc) - _radius * _radius;
    const double discriminant = halfB * halfB - a * c;

    if (discriminant < 0.0)
        return false;

    const double sqrtD = std::sqrt(discriminant);
    double t = (-halfB - sqrtD) / a;
    if (!rayT.surrounds(t)) {
        t = (-halfB + sqrtD) / a;
        if (!rayT.surrounds(t))
            return false;
    }

    const math::Point3d localHit = localRay.at(t);
    result.point = _forwardTrans.transformPoint(localHit);
    result.t = math::Vector3dUtil::length(result.point - ray.getOrigin());
    const math::Vector3d localNormal = localHit.toVector() / _radius;
    result.setFrontFace(ray, math::Vector3dUtil::normalized(_normalMat.transformVector(localNormal)));
    result.material = _materialPtr;
    const double theta = std::acos(-localNormal.getY());
    const double phi = std::atan2(-localNormal.getZ(), localNormal.getX()) + math::PI;
    result.u = phi / (2.0 * math::PI);
    result.v = theta / math::PI;
    return true;
}

math::AABB SphereEntity::getAABB() const noexcept
{
    const math::Point3d corners[8] = {
        _forwardTrans.transformPoint({-_radius, -_radius, -_radius}),
        _forwardTrans.transformPoint({ _radius, -_radius, -_radius}),
        _forwardTrans.transformPoint({-_radius,  _radius, -_radius}),
        _forwardTrans.transformPoint({ _radius,  _radius, -_radius}),
        _forwardTrans.transformPoint({-_radius, -_radius,  _radius}),
        _forwardTrans.transformPoint({ _radius, -_radius,  _radius}),
        _forwardTrans.transformPoint({-_radius,  _radius,  _radius}),
        _forwardTrans.transformPoint({ _radius, _radius,  _radius}),
    };
    double minX = corners[0].getX(), maxX = corners[0].getX();
    double minY = corners[0].getY(), maxY = corners[0].getY();
    double minZ = corners[0].getZ(), maxZ = corners[0].getZ();
    for (int i = 1; i < 8; i++) {
        minX = std::min(minX, corners[i].getX()); maxX = std::max(maxX, corners[i].getX());
        minY = std::min(minY, corners[i].getY()); maxY = std::max(maxY, corners[i].getY());
        minZ = std::min(minZ, corners[i].getZ()); maxZ = std::max(maxZ, corners[i].getZ());
    }
    return math::AABB{.min = {minX, minY, minZ}, .max = {maxX, maxY, maxZ}};
}

}
