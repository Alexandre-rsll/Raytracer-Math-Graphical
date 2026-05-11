/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** ConeEntity
*/

#ifndef CONEENTITY_HPP
    #define CONEENTITY_HPP

    #include "primitives/APrimitive.hpp"

namespace primitivePL {

    class ConeEntity : public APrimitive {
    protected:
        bool intersectLocal(const core::Ray &ray, core::RayCollision &hit) const noexcept override;
    };

}

#endif // CONEENTITY_HPP
