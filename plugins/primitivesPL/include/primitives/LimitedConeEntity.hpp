/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** LimitedConeEntity
*/

#ifndef LIMITEDCONEENTITY_HPP
    #define LIMITEDCONEENTITY_HPP

    #include "primitives/APrimitive.hpp"

namespace primitivePL {

    class LimitedConeEntity : public APrimitive {
    protected:
        bool intersectLocal(const core::Ray &ray, core::RayCollision &hit) const noexcept override;
    };

}

#endif // LIMITEDCONEENTITY_HPP
