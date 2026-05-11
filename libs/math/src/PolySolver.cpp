/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** PolySolver
*/

#include "math/PolySolver.hpp"
#include <cmath>
#include <algorithm>

namespace math {

static constexpr double EPS = 1e-10;

std::vector<double> PolySolver::solveQuadratic(double a, double b, double c) noexcept
{
    double delta = b * b - 4.0 * a * c;
    if (delta < 0.0)
        return {};
    if (delta < EPS)
        return {-b / (2.0 * a)};
    double sq = std::sqrt(delta);
    return {(-b - sq) / (2.0 * a), (-b + sq) / (2.0 * a)};
}

std::vector<double> PolySolver::solveCubic(double a, double b, double c) noexcept
{
    double p = b - a * a / 3.0;
    double q = 2.0 * a * a * a / 27.0 - a * b / 3.0 + c;
    double shift = -a / 3.0;
    double D = q * q / 4.0 + p * p * p / 27.0;

    if (D > EPS) {
        double sqD = std::sqrt(D);
        double u = std::cbrt(-q / 2.0 + sqD);
        double v = std::cbrt(-q / 2.0 - sqD);
        return {u + v + shift};
    }
    if (D > -EPS) {
        if (std::abs(q) < EPS) return {shift};
        double u = std::cbrt(-q / 2.0);
        return {2.0 * u + shift, -u + shift};
    }
    double m = 2.0 * std::sqrt(-p / 3.0);
    double arg = std::clamp(3.0 * q / (p * m), -1.0, 1.0);
    double theta = std::acos(arg) / 3.0;
    constexpr double TWO_PI_3 = 2.0943951023931953;
    return {
        m * std::cos(theta) + shift,
        m * std::cos(theta - TWO_PI_3) + shift,
        m * std::cos(theta - 2.0 * TWO_PI_3) + shift
    };
}

std::vector<double> PolySolver::solveQuartic(double a, double b, double c, double d) noexcept
{
    double shift = -a / 4.0;
    double p = b - 3.0 * a * a / 8.0;
    double q = a * a * a / 8.0 - a * b / 2.0 + c;
    double r = -3.0 * a * a * a * a / 256.0 + a * a * b / 16.0 - a * c / 4.0 + d;

    std::vector<double> roots;

    if (std::abs(q) < EPS) {
        for (double u : solveQuadratic(1.0, p, r)) {
            if (u >= 0.0) {
                double sq = std::sqrt(u);
                roots.push_back(sq + shift);
                roots.push_back(-sq + shift);
            } else if (u > -EPS) {
                roots.push_back(shift);
            }
        }
        return roots;
    }

    auto cubicRoots = solveCubic(-p / 2.0, -r, p * r / 2.0 - q * q / 8.0);

    double m = cubicRoots[0];
    for (double rm : cubicRoots) {
        if (2.0 * rm - p > 0.0) {
            m = rm;
            break;
        }
    }

    double sq2mp = std::sqrt(std::max(0.0, 2.0 * m - p));
    if (sq2mp < EPS)
        return roots;

    double qs2 = q / (2.0 * sq2mp);
    for (double y : solveQuadratic(1.0, sq2mp, m - qs2))
        roots.push_back(y + shift);
    for (double y : solveQuadratic(1.0, -sq2mp, m + qs2))
        roots.push_back(y + shift);
    return roots;
}

}
