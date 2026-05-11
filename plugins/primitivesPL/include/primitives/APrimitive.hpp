/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** APrimitive
*/

#ifndef APRIMITIVE_HPP
    #define APRIMITIVE_HPP

    #include "core/IEntity.hpp"
    #include "math/Mat4.hpp"

namespace primitivePL {

    class APrimitive : public core::IEntity {
    public:
        APrimitive() noexcept = default;
        ~APrimitive() override = default;

        void setTransform(const math::Mat4 &M) noexcept;

        [[nodiscard]] bool hit(const core::Ray &ray, const math::Interval &interval, core::RayCollision &result) const noexcept override;

    protected:
        virtual bool intersectLocal(const core::Ray &localRay, core::RayCollision &localHit) const noexcept = 0;

        math::Mat4 _M;
        math::Mat4 _invM;
    };

}

#endif // APRIMITIVE_HPP
