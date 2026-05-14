/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** PointLight
*/

#ifndef RAYTRACER_POINTLIGHT_HPP
    #define RAYTRACER_POINTLIGHT_HPP

    #include "core/ILight.hpp"

namespace lightsPL {

    class PointLight : public core::ILight {
    public:
        PointLight(
            const math::Point3d &position,
            const core::Color &color,
            double intensity = 1.0
        );
        ~PointLight() override = default;

        [[nodiscard]]
        bool sample(
            const math::Point3d &point,
            core::LightSample &sample
        ) const noexcept override;

    private:
        math::Point3d _position;
        core::Color _color;
        double _intensity;
    };

}

#endif // RAYTRACER_POINTLIGHT_HPP
