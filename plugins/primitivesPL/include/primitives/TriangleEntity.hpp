/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** TriangleEntity
*/

#ifndef TRIANGLEENTITY_HPP
    #define TRIANGLEENTITY_HPP

    #include "primitives/APrimitive.hpp"
    #include "math/Point3X.hpp"

namespace primitivePL {

    class TriangleEntity : public APrimitive {
    public:
        explicit TriangleEntity(
            const math::Point3d &a = {-1.0, 0.0, -1.0},
            const math::Point3d &b = { 1.0, 0.0, -1.0},
            const math::Point3d &c = { 0.0, 0.0, 1.0}) noexcept
            : _a(a), _b(b), _c(c) {}

    protected:
        bool intersectLocal(const core::Ray &ray, core::RayCollision &hit) const noexcept override;

    private:
        math::Point3d _a;
        math::Point3d _b;
        math::Point3d _c;
    };

}

#endif // TRIANGLEENTITY_HPP
