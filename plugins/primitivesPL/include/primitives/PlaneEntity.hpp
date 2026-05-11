/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** PlaneEntity
*/

#ifndef PLANEENTITY_HPP
    #define PLANEENTITY_HPP

    #include "primitives/APrimitive.hpp"

namespace primitivePL {

    class PlaneEntity : public APrimitive {
    protected:
        bool intersectLocal(const core::Ray &ray, core::RayCollision &hit) const noexcept override;
    };

}

#endif // PLANEENTITY_HPP
