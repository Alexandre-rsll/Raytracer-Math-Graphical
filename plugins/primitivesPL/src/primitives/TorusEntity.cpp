/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** TorusEntity
*/

#include "primitives/TorusEntity.hpp"
#include "math/PolySolver.hpp"
#include "math/Vector3X.hpp"
#include <cmath>

namespace primitivePL {

bool TorusEntity::intersectLocal(const core::Ray &ray, core::RayCollision &hit) const noexcept
{
    double ox = ray.getOrigin().getX(), oy = ray.getOrigin().getY(), oz = ray.getOrigin().getZ();
    double dx = ray.getDirection().getX(), dy = ray.getDirection().getY(), dz = ray.getDirection().getZ();

    double R = _R;
    double r = _r;

    double M = dx * dx + dy * dy + dz * dz;
    double H = ox * dx + oy * dy + oz * dz;
    double G = ox * ox + oy * oy + oz * oz + R * R - r * r;
    double A = dx * dx + dz * dz;
    double B = ox * dx + oz * dz;
    double C = ox * ox + oz * oz;

    double c4 = M * M;
    if (std::abs(c4) < 1e-10)
        return false;

    double c3 = 4.0 * M * H;
    double c2 = 4.0 * H * H + 2.0 * M * G - 4.0 * R * R * A;
    double c1 = 4.0 * G * H - 8.0 * R * R * B;
    double c0 = G * G - 4.0 * R * R * C;

    auto roots = math::PolySolver::solveQuartic(c3 / c4, c2 / c4, c1 / c4, c0 / c4);

    double bestT = -1.0;
    for (double t : roots)
        if (t > 1e-8 && (bestT < 0.0 || t < bestT))
            bestT = t;
    if (bestT < 0.0)
        return false;

    hit.t = bestT;
    hit.hitPoint = ray.at(bestT);

    double x = hit.hitPoint.getX(), y = hit.hitPoint.getY(), z = hit.hitPoint.getZ();
    double rho = std::sqrt(x * x + z * z);
    if (rho < 1e-10) {
        hit.vecNormal = {0.0, y > 0.0 ? 1.0 : -1.0, 0.0};
    } else {
        hit.vecNormal = math::Vector3dUtil::normalized({x * (1.0 - R / rho), y, z * (1.0 - R / rho)});
    }
    return true;
}

}
