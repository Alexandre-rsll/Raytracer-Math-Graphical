/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** GlobalLight
*/

#include "lights/GlobalLight.hpp"

#include "math/MathUtil.hpp"

namespace lightsPL {

    GlobalLight::GlobalLight(
        const math::Vector3d &direction,
        const core::Color &color
    )
        : _directionToLight(-math::Vector3dUtil::normalized(direction)),
          _radiance(color)
    {}

    bool GlobalLight::sample(
        const math::Point3d &point,
        core::LightSample &sample
    ) const noexcept
    {
        (void)point;

        sample.directionToLight = _directionToLight;
        sample.radiance = _radiance;
        sample.distance = math::INFINITE;
        sample.pdf = 1.0;

        return true;
    }

}