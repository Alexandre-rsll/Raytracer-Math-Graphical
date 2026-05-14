/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** TorusEntity
*/

#ifndef TORUSENTITY_HPP
    #define TORUSENTITY_HPP

    #include <memory>

    #include "core/IEntity.hpp"
    #include "core/MaterialAccesser.hpp"
    #include "math/MatrixTransformation.hpp"

namespace primitivesPL {

    class TorusEntity : public core::IEntity {
    public:
        explicit TorusEntity(
            const math::Point3d &center,
            double majorR,
            double minorR,
            std::unique_ptr<core::MaterialAccesser> material,
            math::MatrixTransformation trans) noexcept
            : _center(center), _majorR(majorR), _minorR(minorR),
              _material(std::move(material)),
              _materialPtr(_material->ptr()) {}

        ~TorusEntity() override = default;

        [[nodiscard]] bool hit(const core::Ray &ray, const math::Interval &rayT, core::HitRecord &result) const noexcept override;
        [[nodiscard]] math::AABB getAABB() const noexcept override;

    private:
        math::Point3d _center;
        double _majorR;
        double _minorR;
        std::unique_ptr<core::MaterialAccesser> _material;
        const core::IMaterial *_materialPtr;
    };

}

#endif //TORUSENTITY_HPP
