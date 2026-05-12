/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** GlobalLight
*/

#include "lights/GlobalLight.hpp"

#include "math/MathUtil.hpp"

namespace lightsPL {
    math::Vector3d GlobalLight::getLightDirection(const math::Point3d &point) const
    {
        (void) point;
        return _direction;
    }

    core::Color GlobalLight::getIllumination(const math::Point3d &point, const math::Vector3d &normal) const
    {
        const math::Vector3d norm = math::Vector3dUtil::normalized(normal);
        const double dot = norm.dot(_direction);

        if (dot < 0) {
            return core::Color{0, 0, 0};
        }
        return _color * dot;
    }

    double GlobalLight::getDistance(const math::Point3d &point) const
    {
        return math::INFINITE;
    }
}
