/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** FlatColorMaterial
*/
#ifndef RAYTRACER_FLATCOLORMATERIAL_HPP
#define RAYTRACER_FLATCOLORMATERIAL_HPP

#include "core/IMaterial.hpp"

namespace materialsPL {

    class FlatColorMaterial : public core::IMaterial {
    public:
        explicit FlatColorMaterial(const core::Color &color);

        ~FlatColorMaterial() override = default;

        [[nodiscard]]
        core::Color emitted(const core::HitRecord &hit) const override;

        [[nodiscard]]
        bool scatter(
            const core::MaterialContext &ctx,
            core::MaterialSample &sample
        ) const override;

        [[nodiscard]]
        core::Color evaluate(
            const core::MaterialContext &ctx,
            const math::Vector3d &outDir
        ) const override;

        [[nodiscard]]
        double pdf(
            const core::MaterialContext &ctx,
            const math::Vector3d &outDir
        ) const override;

    private:
        core::Color _albedo;
    };

}

#endif // RAYTRACER_FLATCOLORMATERIAL_HPP