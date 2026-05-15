/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** MobiusEntity
*/

#include <cmath>

#include "entity/MobiusEntity.hpp"
#include "math/MathUtil.hpp"

namespace primitivesPL {

MobiusEntity::MobiusEntity(
    const math::Point3d &center,
    double radius,
    double width,
    std::unique_ptr<core::MaterialAccesser> material,
    math::MatrixTransformation trans) noexcept
    : _radius(radius), _width(width),
      _material(std::move(material)),
      _materialPtr(_material->ptr())
{
    _forwardTrans = math::MatrixTransformation::translation(center.toVector()) * trans;
    _invTrans = _forwardTrans.inverse();
    _normalMat = _invTrans.transposed();
}

bool MobiusEntity::hit(const core::Ray &ray, const math::Interval &rayT, core::HitRecord &result) const noexcept
{
    const core::Ray localRay = _invTrans.transformRay(ray);
    const double ox = localRay.getOrigin().getX();
    const double oy = localRay.getOrigin().getY();
    const double oz = localRay.getOrigin().getZ();
    const double dx = localRay.getDirection().getX();
    const double dy = localRay.getDirection().getY();
    const double dz = localRay.getDirection().getZ();
    const double R = _radius;
    const double ddot = dx * dx + dy * dy + dz * dz;
    constexpr int SAMPLES = 48;
    double bestT = -1.0;
    double bestU = 0.0, bestV = 0.0;

    for (int k = 0; k < SAMPLES; k++) {
        double u = 2.0 * math::PI * k / SAMPLES;
        double v = 0.0;
        double t = ((R * std::cos(u) - ox) * dx + (R * std::sin(u) - oy) * dy + (-oz) * dz)
                   / (ddot < 1e-12 ? 1e-12 : ddot);
        if (t < 0.0)
            t = 0.001;

        for (int iter = 0; iter < 32; iter++) {
            const double cu = std::cos(u);
            const double su = std::sin(u);
            const double ch = std::cos(u / 2.0);
            const double sh = std::sin(u / 2.0);
            const double F1 = ox + t * dx - (R + v * ch) * cu;
            const double F2 = oy + t * dy - (R + v * ch) * su;
            const double F3 = oz + t * dz - v * sh;

            if (F1 * F1 + F2 * F2 + F3 * F3 < 1e-18)
                break;

            const double J11 = dx;
            const double J12 = v * sh / 2.0 * cu + (R + v * ch) * su;
            const double J13 = -ch * cu;
            const double J21 = dy;
            const double J22 = v * sh / 2.0 * su - (R + v * ch) * cu;
            const double J23 = -ch * su;
            const double J31 = dz;
            const double J32 = -v * ch / 2.0;
            const double J33 = -sh;

            const double det = J11 * (J22 * J33 - J23 * J32)
                             - J12 * (J21 * J33 - J23 * J31)
                             + J13 * (J21 * J32 - J22 * J31);
            if (std::abs(det) < 1e-12)
                break;

            const double dt = (F1 * (J22 * J33 - J23 * J32)
                              - J12 * (F2 * J33 - J23 * F3)
                              + J13 * (F2 * J32 - J22 * F3)) / det;
            const double du = (J11 * (F2 * J33 - J23 * F3)
                              - F1 * (J21 * J33 - J23 * J31)
                              + J13 * (J21 * F3 - F2 * J31)) / det;
            const double dv = (J11 * (J22 * F3 - F2 * J32)
                              - J12 * (J21 * F3 - F2 * J31)
                              + F1 * (J21 * J32 - J22 * J31)) / det;
            t -= dt;
            u -= du;
            v -= dv;
        }
        {
            const double cu = std::cos(u);
            const double su = std::sin(u);
            const double ch = std::cos(u / 2.0);
            const double sh = std::sin(u / 2.0);
            const double F1 = ox + t * dx - (R + v * ch) * cu;
            const double F2 = oy + t * dy - (R + v * ch) * su;
            const double F3 = oz + t * dz - v * sh;
            if (F1 * F1 + F2 * F2 + F3 * F3 > 1e-6)
                continue;
        }

        if (!rayT.surrounds(t))
            continue;
        if (std::abs(v) > _width)
            continue;
        if (bestT >= 0.0 && std::abs(t - bestT) < 1e-6)
            continue;
        if (bestT < 0.0 || t < bestT) {
            bestT = t;
            bestU = u;
            bestV = v;
        }
    }

    if (bestT < 0.0)
        return false;

    const math::Point3d localHit = localRay.at(bestT);
    result.point = _forwardTrans.transformPoint(localHit);
    result.t = math::Vector3dUtil::length(result.point - ray.getOrigin());
    const double cu = std::cos(bestU);
    const double su = std::sin(bestU);
    const double ch = std::cos(bestU / 2.0);
    const double sh = std::sin(bestU / 2.0);
    const math::Vector3d dMdu = {
        -bestV * sh / 2.0 * cu - (R + bestV * ch) * su,
        -bestV * sh / 2.0 * su + (R + bestV * ch) * cu,
        bestV * ch / 2.0
    };
    const math::Vector3d dMdv = {ch * cu, ch * su, sh};
    const math::Vector3d localNormal = math::Vector3dUtil::normalized(dMdu.cross(dMdv));

    result.setFrontFace(ray, math::Vector3dUtil::normalized(_normalMat.transformVector(localNormal)));
    result.material = _materialPtr;
    result.u = std::fmod(bestU + 4.0 * math::PI, 2.0 * math::PI) / (2.0 * math::PI);
    result.v = (bestV + _width) / (2.0 * _width);
    return true;
}

math::AABB MobiusEntity::getAABB() const noexcept
{
    const double bound = _radius + _width;
    const math::Point3d corners[8] = {
        _forwardTrans.transformPoint({-bound, -bound, -_width}),
        _forwardTrans.transformPoint({ bound, -bound, -_width}),
        _forwardTrans.transformPoint({-bound, bound, -_width}),
        _forwardTrans.transformPoint({ bound, bound, -_width}),
        _forwardTrans.transformPoint({-bound, -bound, _width}),
        _forwardTrans.transformPoint({ bound, -bound, _width}),
        _forwardTrans.transformPoint({-bound, bound, _width}),
        _forwardTrans.transformPoint({ bound, bound, _width}),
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
