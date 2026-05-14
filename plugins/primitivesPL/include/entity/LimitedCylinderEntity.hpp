/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** LimitedCylinderEntity
*/

#ifndef LIMITEDCYLINDERENTITY_HPP
    #define LIMITEDCYLINDERENTITY_HPP

    #include <memory>

    #include "core/IEntity.hpp"
    #include "core/MaterialAccesser.hpp"
    #include "math/MatrixTransformation.hpp"

namespace primitivesPL {

    class LimitedCylinderEntity : public core::IEntity {
    public:
        explicit LimitedCylinderEntity(
            const math::Point3d &baseCenter,
            double radius,
            double height,
            std::unique_ptr<core::MaterialAccesser> material,
            math::MatrixTransformation trans) noexcept
            : _baseCenter(baseCenter), _radius(radius), _height(height),
              _material(std::move(material)),
              _materialPtr(_material->ptr()) {}

        ~LimitedCylinderEntity() override = default;

        [[nodiscard]] bool hit(const core::Ray &ray, const math::Interval &rayT, core::HitRecord &result) const noexcept override;
        [[nodiscard]] math::AABB getAABB() const noexcept override;

    private:
        math::Point3d _baseCenter;
        double _radius;
        double _height;
        std::unique_ptr<core::MaterialAccesser> _material;
        const core::IMaterial *_materialPtr;
    };

}

#endif //LIMITEDCYLINDERENTITY_HPP
