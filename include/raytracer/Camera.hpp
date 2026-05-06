/*
** EPITECH PROJECT, 2026
** bsOpenCL
** File description:
** Camera
*/

#ifndef CAMERA_HPP
    #define CAMERA_HPP

    #include "math/Point3X.hpp"
    #include "math/Vector3X.hpp"
    #include "raytracer/Ray.hpp"

namespace raytracer {

    class Camera {
    public:
        explicit Camera()
            : _direction(0, 1, 0),
              _origin(0, 0, 0),
              _rollDeg(0),
              _fovDeg(90),
              _aspectRatio(16.0 / 9.0)
        {
            _updateScreenView();
        }

        explicit Camera(
            const math::Vector3d &direction,
            const math::Point3d &origin = math::Point3d(),
            const double rollDeg = 0,
            const double fovDeg = 90,
            const double aspectRatio = 16.0 / 9.0)
            : _direction(direction),
              _origin(origin),
              _rollDeg(rollDeg),
              _fovDeg(fovDeg),
              _aspectRatio(aspectRatio)
        {
            _updateScreenView();
        }

        [[nodiscard]] Ray getRay(double u, double v) const noexcept;

        void setDirection(const math::Vector3d &direction)
        {
            _direction = direction;
            _updateScreenView();
        }

        void setOrigin(const math::Point3d &origin)
        {
            _origin = origin;
            _updateScreenView();
        }

        void setRollDeg(const double rollDeg)
        {
            _rollDeg = rollDeg;
            _updateScreenView();
        }

        void setFovDeg(const double fovDeg)
        {
            _fovDeg = fovDeg;
            _updateScreenView();
        }

        void setAspectRatio(const double aspectRatio)
        {
            _aspectRatio = aspectRatio;
            _updateScreenView();
        }

    private:
        math::Vector3d _direction;
        math::Point3d _origin;

        double _rollDeg;
        double _fovDeg;
        double _aspectRatio;

        math::Point3d _screenOrigin;
        math::Vector3d _bottomVec;
        math::Vector3d _leftVec;

        void _updateScreenView();
    };
}

#endif //CAMERA_HPP
