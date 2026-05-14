/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** PointLight
*/

#include <cmath>

#include "lights/PointLight.hpp"

namespace lightsPL {

    PointLight::PointLight(
        const math::Point3d &position,
        const core::Color &color,
        const double intensity
    ) :
        _position(position),
        _color(color),
        _intensity(intensity)
    {}

    bool PointLight::sample(
        const math::Point3d &point,
        core::LightSample &sample
    ) const noexcept
    {
        math::Vector3d toLight = _position - point;

        const double distanceSquared = math::Vector3dUtil::lengthSquared(toLight);

        if (distanceSquared <= 1e-8)
            return false;

        const double distance = std::sqrt(distanceSquared);

        const math::Vector3d direction =
            toLight / distance;

        sample.directionToLight = direction;
        sample.distance = distance;
        sample.radiance =
            _color * (_intensity / distanceSquared);
        sample.pdf = 1.0;
        return true;
    }

}
