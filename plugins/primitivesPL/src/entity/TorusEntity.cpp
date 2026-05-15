/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** TorusEntity
*/

#include <cmath>

#include "entity/TorusEntity.hpp"
#include "math/PolySolver.hpp"
#include "math/MathUtil.hpp"

namespace primitivesPL {

TorusEntity::TorusEntity(
    const math::Point3d &center,
    double majorR,
    double minorR,
    std::unique_ptr<core::MaterialAccesser> material,
    math::MatrixTransformation trans) noexcept
    : _majorR(majorR), _minorR(minorR),
      _material(std::move(material)),
      _materialPtr(_material->ptr())
{
    _forwardTrans = math::MatrixTransformation::translation(center.toVector()) * trans;
    _invTrans = _forwardTrans.inverse();
    _normalMat = _invTrans.transposed();
}

bool TorusEntity::hit(const core::Ray &ray, const math::Interval &rayT, core::HitRecord &result) const noexcept
{
    const core::Ray localRay = _invTrans.transformRay(ray);
    const double ox = localRay.getOrigin().getX();
    const double oy = localRay.getOrigin().getY();
    const double oz = localRay.getOrigin().getZ();
    const double dx = localRay.getDirection().getX();
    const double dy = localRay.getDirection().getY();
    const double dz = localRay.getDirection().getZ();
    const double R = _majorR;
    const double r = _minorR;
    const double M = dx * dx + dy * dy + dz * dz;
    const double H = ox * dx + oy * dy + oz * dz;
    const double G = ox * ox + oy * oy + oz * oz + R * R - r * r;
    const double A = dx * dx + dz * dz;
    const double B = ox * dx + oz * dz;
    const double C = ox * ox + oz * oz;
    const double c4 = M * M;

    if (std::abs(c4) < 1e-10)
        return false;
    const double c3 = 4.0 * M * H;
    const double c2 = 4.0 * H * H + 2.0 * M * G - 4.0 * R * R * A;
    const double c1 = 4.0 * G * H - 8.0 * R * R * B;
    const double c0 = G * G - 4.0 * R * R * C;
    const auto roots = math::PolySolver::solveQuartic(c3 / c4, c2 / c4, c1 / c4, c0 / c4);
    double bestT = -1.0;

    for (double t : roots)
        if (rayT.surrounds(t) && (bestT < 0.0 || t < bestT))
            bestT = t;
    if (bestT < 0.0)
        return false;

    const math::Point3d localHit = localRay.at(bestT);
    result.point = _forwardTrans.transformPoint(localHit);
    result.t = math::Vector3dUtil::length(result.point - ray.getOrigin());
    const double lx = localHit.getX();
    const double ly = localHit.getY();
    const double lz = localHit.getZ();
    const double rho = std::sqrt(lx * lx + lz * lz);
    math::Vector3d localNormal;

    if (rho < 1e-10) {
        localNormal = {0.0, ly > 0.0 ? 1.0 : -1.0, 0.0};
    } else {
        localNormal = math::Vector3dUtil::normalized({lx * (1.0 - R / rho), ly, lz * (1.0 - R / rho)});
    }
    result.setFrontFace(ray, math::Vector3dUtil::normalized(_normalMat.transformVector(localNormal)));
    result.material = _materialPtr;
    result.u = (std::atan2(lz, lx) + math::PI) / (2.0 * math::PI);
    const double rho2 = std::sqrt(lx * lx + lz * lz);
    result.v = (std::atan2(ly, rho2 - R) + math::PI) / (2.0 * math::PI);
    return true;
}

math::AABB TorusEntity::getAABB() const noexcept
{
    const double bound = _majorR + _minorR;
    const math::Point3d corners[8] = {
        _forwardTrans.transformPoint({-bound, -_minorR, -bound}),
        _forwardTrans.transformPoint({ bound, -_minorR, -bound}),
        _forwardTrans.transformPoint({-bound, _minorR, -bound}),
        _forwardTrans.transformPoint({ bound, _minorR, -bound}),
        _forwardTrans.transformPoint({-bound, -_minorR, bound}),
        _forwardTrans.transformPoint({ bound, -_minorR, bound}),
        _forwardTrans.transformPoint({-bound, _minorR, bound}),
        _forwardTrans.transformPoint({ bound, _minorR, bound}),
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
