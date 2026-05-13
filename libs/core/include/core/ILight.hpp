/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** ILight
*/

#ifndef RAYTRACER_ILIGHT_HPP
    #define RAYTRACER_ILIGHT_HPP

    #include "math/Point3X.hpp"
    #include "core/Color.hpp"

namespace core {

    struct LightSample {
        math::Vector3d directionToLight;
        Color radiance;
        double distance;
        double pdf = 1.0;
    };

    class ILight {
    public:
        virtual ~ILight() = default;

        [[nodiscard]]
        virtual bool sample(const math::Point3d &point, LightSample &sample) const noexcept = 0;
    };
}

#endif //RAYTRACER_ILIGHT_HPP
