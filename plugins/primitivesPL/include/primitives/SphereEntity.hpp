/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** SphereEntity
*/

#ifndef SPHEREENTITY_HPP
    #define SPHEREENTITY_HPP

    #include "primitives/APrimitive.hpp"

namespace primitivePL {

    class SphereEntity : public APrimitive {
    protected:
        bool intersectLocal(const core::Ray &ray, core::RayCollision &hit) const noexcept override;
    };

}

#endif // SPHEREENTITY_HPP
