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
            const Vector3d &direction,
            const Point3d &origin = Point3d(),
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

        void setDirection(const Vector3d &direction)
        {
            _direction = direction;
            _updateScreenView();
        }

        void setOrigin(const Point3d &origin)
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
        Vector3d _direction;
        Point3d _origin;

        double _rollDeg;
        double _fovDeg;
        double _aspectRatio;

        Point3d _screenOrigin;
        Vector3d _bottomVec;
        Vector3d _leftVec;

        void _updateScreenView();
    };
}

#endif //CAMERA_HPP
