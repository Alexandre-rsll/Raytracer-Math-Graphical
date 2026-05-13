/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** MirrorMaterial
*/

#ifndef RAYTRACER_MIRRORMATERIAL_HPP
    #define RAYTRACER_MIRRORMATERIAL_HPP

    #include "core/IMaterial.hpp"

namespace materialsPL {

    class MirrorMaterial : public core::IMaterial {
    public:
        explicit MirrorMaterial(
            const core::Color &reflectance = core::Color{1.0, 1.0, 1.0}
        );

        ~MirrorMaterial() override = default;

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
        core::Color _reflectance;
    };

}

#endif // RAYTRACER_MIRRORMATERIAL_HPP
