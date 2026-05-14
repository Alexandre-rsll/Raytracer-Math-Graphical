/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** CylinderEntity
*/

#ifndef CYLINDERENTITY_HPP
    #define CYLINDERENTITY_HPP

    #include <memory>

    #include "core/IEntity.hpp"
    #include "core/MaterialAccesser.hpp"
    #include "math/MatrixTransformation.hpp"

namespace primitivesPL {

    class CylinderEntity : public core::IEntity {
    public:
        explicit CylinderEntity(
            const math::Point3d &center,
            double radius,
            std::unique_ptr<core::MaterialAccesser> material,
            math::MatrixTransformation trans) noexcept
            : _center(center), _radius(radius),
              _material(std::move(material)),
              _materialPtr(_material->ptr()) {}

        ~CylinderEntity() override = default;

        [[nodiscard]] bool hit(const core::Ray &ray, const math::Interval &rayT, core::HitRecord &result) const noexcept override;
        [[nodiscard]] math::AABB getAABB() const noexcept override;

    private:
        math::Point3d _center;
        double _radius;
        std::unique_ptr<core::MaterialAccesser> _material;
        const core::IMaterial *_materialPtr;
    };

}

#endif //CYLINDERENTITY_HPP
