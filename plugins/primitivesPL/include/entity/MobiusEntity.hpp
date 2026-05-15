/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** MobiusEntity
*/

#ifndef MOBIUSENTITY_HPP
    #define MOBIUSENTITY_HPP

    #include <memory>

    #include "core/IEntity.hpp"
    #include "math/MatrixTransformation.hpp"
    #include "core/IMaterial.hpp"

namespace primitivesPL {

    class MobiusEntity : public core::IEntity {
    public:
        explicit MobiusEntity(
            const math::Point3d &center,
            double radius,
            double width,
            std::unique_ptr<core::MaterialAccesser> material,
            math::MatrixTransformation trans) noexcept;

        ~MobiusEntity() override = default;

        [[nodiscard]] bool hit(const core::Ray &ray, const math::Interval &rayT, core::HitRecord &result) const noexcept override;
        [[nodiscard]] math::AABB getAABB() const noexcept override;

    private:
        double _radius;
        double _width;
        math::MatrixTransformation _forwardTrans;
        math::MatrixTransformation _invTrans;
        math::MatrixTransformation _normalMat;
        std::unique_ptr<core::MaterialAccesser> _material;
        const core::IMaterial *_materialPtr;
    };

}

#endif //MOBIUSENTITY_HPP
