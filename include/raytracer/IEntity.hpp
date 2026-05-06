/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** IEntity
*/

#ifndef IENTITY_HPP
    #define IENTITY_HPP

    #include "math/Interval.hpp"
    #include "raytracer/Ray.hpp"

namespace raytracer {

    class IEntity {
    public:
        virtual ~IEntity() = default;

        [[nodiscard]] virtual bool hit(const Ray &ray, const math::Interval &interval, RayCollision &result) const noexcept = 0;
    };
}

#endif //IENTITY_HPP