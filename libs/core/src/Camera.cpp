/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** Camera
*/

#include "core/Camera.hpp"

#include <iostream>

#include "math/MathUtil.hpp"

namespace core {
    void Camera::_updateScreenView()
    {
        const math::Vector3d forward = math::Vector3dUtil::normalized(_direction);

        math::Vector3d worldUp(0, 0, 1);

        if (std::abs(forward.dot(worldUp)) > 0.999)
            worldUp = math::Vector3d(0, 1, 0);

        const math::Vector3d right = math::Vector3dUtil::normalized(forward.cross(worldUp));
        const math::Vector3d up = math::Vector3dUtil::normalized(right.cross(forward));

        const double rollRad = math::MathUtil::degToRad(_rollDeg);
        const double cosR = std::cos(rollRad);
        const double sinR = std::sin(rollRad);

        const math::Vector3d rolledRight = right * cosR + up * sinR;
        const math::Vector3d rolledUp = up * cosR - right * sinR;

        const double fovRad = math::MathUtil::degToRad(_fovDeg);
        const double viewportHeight = 2.0 * std::tan(fovRad / 2.0);
        const double viewportWidth = viewportHeight * _aspectRatio;

        const math::Point3d center = _origin + forward;

        _bottomVec = rolledRight * viewportWidth;
        _leftVec = rolledUp * viewportHeight;

        _screenOrigin = center - _bottomVec * 0.5 - _leftVec * 0.5;
    }

    [[nodiscard]] Ray Camera::getRay(const double u, const double v) const noexcept
    {
        const math::Point3d target =
            _screenOrigin + _bottomVec * u + _leftVec * v;
        return Ray(_origin, math::Vector3dUtil::normalized(target - _origin));
    }
}
