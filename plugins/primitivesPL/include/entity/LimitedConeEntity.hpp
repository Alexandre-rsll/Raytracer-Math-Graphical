/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** LimitedConeEntity
*/

#ifndef LIMITEDCONEENTITY_HPP
    #define LIMITEDCONEENTITY_HPP

    #include <memory>

    #include "core/IEntity.hpp"
    #include "core/MaterialAccesser.hpp"
    #include "math/MatrixTransformation.hpp"

namespace primitivesPL {

    class LimitedConeEntity : public core::IEntity {
    public:
        explicit LimitedConeEntity(
            const math::Point3d &apex,
            double radius,
            double height,
            std::unique_ptr<core::MaterialAccesser> material,
            math::MatrixTransformation trans) noexcept;

        ~LimitedConeEntity() override = default;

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

#endif //LIMITEDCONEENTITY_HPP
