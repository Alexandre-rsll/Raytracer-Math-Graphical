/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** LimitedCylinderEntity
*/

#ifndef LIMITEDCYLINDERENTITY_HPP
    #define LIMITEDCYLINDERENTITY_HPP

    #include "primitives/APrimitive.hpp"

namespace primitivePL {

    class LimitedCylinderEntity : public APrimitive {
    protected:
        bool intersectLocal(const core::Ray &ray, core::RayCollision &hit) const noexcept override;
    };

}

#endif // LIMITEDCYLINDERENTITY_HPP
