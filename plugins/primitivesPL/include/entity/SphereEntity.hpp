/*
** EPITECH PROJECT, 2026
** bsOpenCL
** File description:
** SphereEntity
*/

#ifndef SPHEREENTITY_HPP
    #define SPHEREENTITY_HPP

    #include <memory>

    #include "core/IEntity.hpp"
    #include "core/IMaterial.hpp"
    #include "math/MatrixTransformation.hpp"

namespace primitivesPL {

    class SphereEntity : public core::IEntity {
    public:
        explicit SphereEntity(
            const math::Point3d &origin,
            double radius,
            std::unique_ptr<core::MaterialAccesser> material,
            math::MatrixTransformation trans) noexcept;

        ~SphereEntity() override = default;

        [[nodiscard]] bool hit(const core::Ray &ray, const math::Interval &rayT, core::HitRecord &result) const noexcept override;
        [[nodiscard]] math::AABB getAABB() const noexcept override;

    private:
        double _radius;
        math::MatrixTransformation _forwardTrans;
        math::MatrixTransformation _invTrans;
        math::MatrixTransformation _normalMat;
        std::unique_ptr<core::MaterialAccesser> _material;
        const core::IMaterial *_materialPtr;
    };

}

#endif //SPHEREENTITY_HPP
