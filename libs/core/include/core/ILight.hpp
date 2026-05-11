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



    class ILight {
    public:
        virtual ~ILight() = default;

        [[nodiscard]] virtual math::Vector3d getLightDirection(const math::Point3d &point) const = 0;
        [[nodiscard]] virtual double getDistance(const math::Point3d &point) const = 0;
        [[nodiscard]] virtual Color getIllumination(const math::Point3d &point, const math::Vector3d &normal) const = 0;
    };

}

#endif //RAYTRACER_ILIGHT_HPP
