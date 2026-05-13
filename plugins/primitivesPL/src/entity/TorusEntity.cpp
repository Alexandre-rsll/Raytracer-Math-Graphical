/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** TorusEntity
*/

#include <cmath>

#include "entity/TorusEntity.hpp"
#include "math/PolySolver.hpp"

namespace primitivesPL {

bool TorusEntity::hit(const core::Ray &ray, const math::Interval &rayT, core::HitRecord &result) const noexcept
{
    const double ox = ray.getOrigin().getX() - _center.getX();
    const double oy = ray.getOrigin().getY() - _center.getY();
    const double oz = ray.getOrigin().getZ() - _center.getZ();
    const double dx = ray.getDirection().getX();
    const double dy = ray.getDirection().getY();
    const double dz = ray.getDirection().getZ();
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
    result.t = bestT;
    result.point = ray.at(bestT);

    const double lx = result.point.getX() - _center.getX();
    const double ly = result.point.getY() - _center.getY();
    const double lz = result.point.getZ() - _center.getZ();
    const double rho = std::sqrt(lx * lx + lz * lz);
    math::Vector3d outwardNormal;

    if (rho < 1e-10) {
        outwardNormal = {0.0, ly > 0.0 ? 1.0 : -1.0, 0.0};
    } else {
        outwardNormal = math::Vector3dUtil::normalized({lx * (1.0 - R / rho), ly, lz * (1.0 - R / rho)});
    }
    result.setFrontFace(ray, outwardNormal);
    result.material = _materialPtr;
    return true;
}

math::AABB TorusEntity::getAABB() const noexcept
{
    const double bound = _majorR + _minorR;
    return math::AABB{
        .min = {_center.getX() - bound, _center.getY() - _minorR, _center.getZ() - bound},
        .max = {_center.getX() + bound, _center.getY() + _minorR, _center.getZ() + bound}};
}

}
