/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** ConeEntity
*/

#ifndef CONEENTITY_HPP
    #define CONEENTITY_HPP

    #include <memory>

    #include "core/IEntity.hpp"
    #include "core/MaterialAccesser.hpp"
    #include "math/MatrixTransformation.hpp"

namespace primitivesPL {

    class ConeEntity : public core::IEntity {
    public:
        explicit ConeEntity(
            const math::Point3d &apex,
            std::unique_ptr<core::MaterialAccesser> material,
            math::MatrixTransformation trans) noexcept
            : _apex(apex),
              _material(std::move(material)),
              _materialPtr(_material->ptr()) {}

        ~ConeEntity() override = default;

        [[nodiscard]] bool hit(const core::Ray &ray, const math::Interval &rayT, core::HitRecord &result) const noexcept override;
        [[nodiscard]] math::AABB getAABB() const noexcept override;

    private:
        math::Point3d _apex;
        std::unique_ptr<core::MaterialAccesser> _material;
        const core::IMaterial *_materialPtr;
    };

}

#endif //CONEENTITY_HPP
