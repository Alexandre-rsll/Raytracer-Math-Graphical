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
        explicit GlobalLight(const math::Vector3d &direction, const core::Color &color) :
        _direction(math::Vector3dUtil::normalized(direction)),
        _color(color) {};

        ~GlobalLight() override = default;

        [[nodiscard]] core::Color getIllumination(const math::Point3d &point, const math::Vector3d &normal) const override;
        [[nodiscard]] double getDistance(const math::Point3d &point) const override;
        [[nodiscard]] math::Vector3d getLightDirection(const math::Point3d &point) const override;

    private:
        math::Vector3d _direction;
        core::Color _color;
    };
}

#endif //RAYTRACER_GLOBALLIGHT_HPP
