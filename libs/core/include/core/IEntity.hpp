/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** IEntity
*/

#ifndef IENTITY_HPP
    #define IENTITY_HPP

    #include "math/Interval.hpp"
    #include "core/Ray.hpp"
    #include "math/AABB.hpp"

namespace core {

    class IEntity {
    public:
        virtual ~IEntity() = default;

        [[nodiscard]]
        virtual bool hit(const Ray &ray, const math::Interval &interval, HitRecord &result) const noexcept = 0;

        [[nodiscard]]
        virtual math::AABB getAABB() const noexcept = 0;
    };
}

#endif //IENTITY_HPP