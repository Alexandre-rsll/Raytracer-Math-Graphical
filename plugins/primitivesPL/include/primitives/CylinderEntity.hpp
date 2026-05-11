/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** CylinderEntity
*/

#ifndef CYLINDERENTITY_HPP
    #define CYLINDERENTITY_HPP

    #include "primitives/APrimitive.hpp"

namespace primitivePL {

    class CylinderEntity : public APrimitive {
    protected:
        bool intersectLocal(const core::Ray &ray, core::RayCollision &hit) const noexcept override;
    };

}

#endif // CYLINDERENTITY_HPP
