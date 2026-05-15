/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** LimitedCylinderEntity
*/

#include <cmath>

#include "entity/LimitedCylinderEntity.hpp"
#include "math/MathUtil.hpp"

namespace primitivesPL {

LimitedCylinderEntity::LimitedCylinderEntity(
    const math::Point3d &baseCenter,
    double radius,
    double height,
    std::unique_ptr<core::MaterialAccesser> material,
    math::MatrixTransformation trans) noexcept
    : _radius(radius), _height(height),
      _material(std::move(material)),
      _materialPtr(_material->ptr())
{
    _forwardTrans = math::MatrixTransformation::translation(baseCenter.toVector()) * trans;
    _invTrans = _forwardTrans.inverse();
    _normalMat = _invTrans.transposed();
}

bool LimitedCylinderEntity::hit(const core::Ray &ray, const math::Interval &rayT, core::HitRecord &result) const noexcept
{
    const core::Ray localRay = _invTrans.transformRay(ray);
    const double ox = localRay.getOrigin().getX();
    const double oy = localRay.getOrigin().getY();
    const double oz = localRay.getOrigin().getZ();
    const double dx = localRay.getDirection().getX();
    const double dy = localRay.getDirection().getY();
    const double dz = localRay.getDirection().getZ();
    double bestT = -1.0;
    math::Vector3d bestLocalN;
    const double a = dx * dx + dz * dz;

    if (std::abs(a) > 1e-8) {
        const double b = 2.0 * (ox * dx + oz * dz);
        const double c = ox * ox + oz * oz - _radius * _radius;
        const double delta = b * b - 4.0 * a * c;

        if (delta >= 0.0) {
            const double sqrtD = std::sqrt(delta);
            for (int sign : {-1, 1}) {
                const double t = (-b + sign * sqrtD) / (2.0 * a);
                if (!rayT.surrounds(t))
                    continue;
                const double y = oy + t * dy;
                if (y >= 0.0 && y <= _height && (bestT < 0.0 || t < bestT)) {
                    bestT = t;
                    const math::Point3d p = localRay.at(t);
                    bestLocalN = math::Vector3dUtil::normalized({p.getX(), 0.0, p.getZ()});
                }
            }
        }
    }
    if (std::abs(dy) > 1e-8) {
        for (double capY : {0.0, _height}) {
            const double t = (capY - oy) / dy;
            if (!rayT.surrounds(t))
                continue;
            const math::Point3d p = localRay.at(t);
            if (p.getX() * p.getX() + p.getZ() * p.getZ() <= _radius * _radius && (bestT < 0.0 || t < bestT)) {
                bestT = t;
                bestLocalN = {0.0, capY > 0.0 ? 1.0 : -1.0, 0.0};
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

math::AABB LimitedCylinderEntity::getAABB() const noexcept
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
