/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** LimitedConeEntity
*/

#include <cmath>

#include "entity/LimitedConeEntity.hpp"
#include "math/MathUtil.hpp"

namespace primitivesPL {

LimitedConeEntity::LimitedConeEntity(
    const math::Point3d &apex,
    double radius,
    double height,
    std::unique_ptr<core::MaterialAccesser> material,
    math::MatrixTransformation trans) noexcept
    : _radius(radius), _height(height),
      _material(std::move(material)),
      _materialPtr(_material->ptr())
{
    _forwardTrans = math::MatrixTransformation::translation(apex.toVector()) * trans;
    _invTrans = _forwardTrans.inverse();
    _normalMat = _invTrans.transposed();
}

bool LimitedConeEntity::hit(const core::Ray &ray, const math::Interval &rayT, core::HitRecord &result) const noexcept
{
    const core::Ray localRay = _invTrans.transformRay(ray);
    const double k = _radius / _height;
    const double k2 = k * k;
    const double ox = localRay.getOrigin().getX();
    const double oy = localRay.getOrigin().getY();
    const double oz = localRay.getOrigin().getZ();
    const double dx = localRay.getDirection().getX();
    const double dy = localRay.getDirection().getY();
    const double dz = localRay.getDirection().getZ();
    const double a = dx * dx + dz * dz - k2 * dy * dy;
    const double b = 2.0 * (ox * dx + oz * dz - k2 * oy * dy);
    const double c = ox * ox + oz * oz - k2 * oy * oy;
    double bestT = -1.0;
    math::Vector3d bestLocalN;

    auto tryT = [&](double t) {
        if (!rayT.surrounds(t))
            return;
        const double y = localRay.getOrigin().getY() + t * dy;
        if (y < 0.0 || y > _height)
            return;
        if (bestT < 0.0 || t < bestT) {
            bestT = t;
            const math::Point3d p = localRay.at(t);
            bestLocalN = math::Vector3dUtil::normalized({p.getX(), -k2 * p.getY(), p.getZ()});
        }
    };

    if (std::abs(a) < 1e-8) {
        if (std::abs(b) > 1e-8)
            tryT(-c / b);
    } else {
        const double delta = b * b - 4.0 * a * c;
        if (delta >= 0.0) {
            const double sqrtD = std::sqrt(delta);
            tryT((-b - sqrtD) / (2.0 * a));
            tryT((-b + sqrtD) / (2.0 * a));
        }
    }

    if (std::abs(dy) > 1e-8) {
        const double t = (_height - oy) / dy;
        if (rayT.surrounds(t)) {
            const math::Point3d p = localRay.at(t);
            if (p.getX() * p.getX() + p.getZ() * p.getZ() <= _radius * _radius && (bestT < 0.0 || t < bestT)) {
                bestT = t;
                bestLocalN = {0.0, 1.0, 0.0};
            }
        }
    }
    if (bestT < 0.0)
        return false;
    const math::Point3d localHit = localRay.at(bestT);
    result.point = _forwardTrans.transformPoint(localHit);
    result.t = math::Vector3dUtil::length(result.point - ray.getOrigin());
    result.setFrontFace(ray, math::Vector3dUtil::normalized(_normalMat.transformVector(bestLocalN)));
    result.material = _materialPtr;
    result.u = (std::atan2(localHit.getZ(), localHit.getX()) + math::PI) / (2.0 * math::PI);
    result.v = localHit.getY() / _height;
    return true;
}

math::AABB LimitedConeEntity::getAABB() const noexcept
{
    const math::Point3d corners[8] = {
        _forwardTrans.transformPoint({-_radius, 0.0, -_radius}),
        _forwardTrans.transformPoint({ _radius, 0.0, -_radius}),
        _forwardTrans.transformPoint({-_radius, _height, -_radius}),
        _forwardTrans.transformPoint({ _radius, _height, -_radius}),
        _forwardTrans.transformPoint({-_radius, 0.0, _radius}),
        _forwardTrans.transformPoint({ _radius, 0.0, _radius}),
        _forwardTrans.transformPoint({-_radius, _height, _radius}),
        _forwardTrans.transformPoint({ _radius, _height, _radius}),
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
