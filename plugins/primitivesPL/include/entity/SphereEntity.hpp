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
    #include "core/MaterialAccesser.hpp"
    #include "math/MatrixTransformation.hpp"

namespace primitivesPL {

    class SphereEntity : public core::IEntity {
    public:
        explicit SphereEntity(
            const math::Point3d &origin, const double radius,
            std::unique_ptr<core::MaterialAccesser> material,
            math::MatrixTransformation trans) noexcept : _origin(origin), _radius(radius), _material(std::move(material)), _materialPtr(_material->ptr()) {};

        ~SphereEntity() override = default;

        [[nodiscard]]
        bool hit(const core::Ray &ray, const math::Interval &rayT, core::HitRecord &result) const noexcept override;

        [[nodiscard]]
        math::AABB getAABB() const noexcept override;


    private:
        math::Point3d _origin;
        double _radius;
        std::unique_ptr<core::MaterialAccesser> _material;
        const core::IMaterial *_materialPtr;
    };

}

#endif //SPHEREENTITY_HPP
