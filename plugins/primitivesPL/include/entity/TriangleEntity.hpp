/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** TriangleEntity
*/

#ifndef TRIANGLEENTITY_HPP
    #define TRIANGLEENTITY_HPP

    #include <memory>

    #include "core/IEntity.hpp"
    #include "core/MaterialAccesser.hpp"
    #include "math/MatrixTransformation.hpp"

namespace primitivesPL {

    class TriangleEntity : public core::IEntity {
    public:
        explicit TriangleEntity(
            const math::Point3d &a,
            const math::Point3d &b,
            const math::Point3d &c,
            std::unique_ptr<core::MaterialAccesser> material,
            math::MatrixTransformation trans) noexcept
            : _a(a), _b(b), _c(c),
              _material(std::move(material)),
              _materialPtr(_material->ptr()) {}

        ~TriangleEntity() override = default;

        [[nodiscard]] bool hit(const core::Ray &ray, const math::Interval &rayT, core::HitRecord &result) const noexcept override;
        [[nodiscard]] math::AABB getAABB() const noexcept override;

    private:
        math::Point3d _a;
        math::Point3d _b;
        math::Point3d _c;
        std::unique_ptr<core::MaterialAccesser> _material;
        const core::IMaterial *_materialPtr;
    };

}

#endif //TRIANGLEENTITY_HPP
