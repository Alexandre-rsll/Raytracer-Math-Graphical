/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** PlaneEntity
*/

#ifndef PLANEENTITY_HPP
    #define PLANEENTITY_HPP

    #include <memory>

    #include "core/IEntity.hpp"
    #include "core/MaterialAccesser.hpp"
    #include "math/MatrixTransformation.hpp"

namespace primitivesPL {

    class PlaneEntity : public core::IEntity {
    public:
        explicit PlaneEntity(
            const math::Vector3d &normal,
            const math::Point3d &point,
            std::unique_ptr<core::MaterialAccesser> material,
            math::MatrixTransformation trans) noexcept
            : _normal(math::Vector3dUtil::normalized(normal)),
              _d(_normal.dot(point.toVector())),
              _material(std::move(material)),
              _materialPtr(_material->ptr()) {}

        ~PlaneEntity() override = default;

        [[nodiscard]] bool hit(const core::Ray &ray, const math::Interval &rayT, core::HitRecord &result) const noexcept override;
        [[nodiscard]] math::AABB getAABB() const noexcept override;

    private:
        math::Vector3d _normal;
        double _d;
        std::unique_ptr<core::MaterialAccesser> _material;
        const core::IMaterial *_materialPtr;
    };

}

#endif //PLANEENTITY_HPP
