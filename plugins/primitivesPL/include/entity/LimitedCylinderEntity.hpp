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
            math::MatrixTransformation trans) noexcept;

        ~LimitedCylinderEntity() override = default;

        [[nodiscard]] bool hit(const core::Ray &ray, const math::Interval &rayT, core::HitRecord &result) const noexcept override;
        [[nodiscard]] math::AABB getAABB() const noexcept override;

    private:
        double _radius;
        double _height;
        math::MatrixTransformation _forwardTrans;
        math::MatrixTransformation _invTrans;
        math::MatrixTransformation _normalMat;
        std::unique_ptr<core::MaterialAccesser> _material;
        const core::IMaterial *_materialPtr;
    };

}

#endif //LIMITEDCYLINDERENTITY_HPP
