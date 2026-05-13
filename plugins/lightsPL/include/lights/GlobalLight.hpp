/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** GlobalLight
*/

#ifndef RAYTRACER_GLOBALLIGHT_HPP
    #define RAYTRACER_GLOBALLIGHT_HPP

    #include "core/ILight.hpp"

namespace lightsPL {

    class GlobalLight : public core::ILight {
    public:
        explicit GlobalLight(
            const math::Vector3d &direction,
            const core::Color &color
        );

        ~GlobalLight() override = default;

        [[nodiscard]]
        bool sample(
            const math::Point3d &point,
            core::LightSample &sample
        ) const noexcept override;

    private:
        math::Vector3d _directionToLight;
        core::Color _radiance;
    };

}

#endif //RAYTRACER_GLOBALLIGHT_HPP