/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** GlassMaterial
*/

#ifndef GLASSMATERIAL_HPP
    #define GLASSMATERIAL_HPP

    #include "core/IMaterial.hpp"
    #include "core/ITexture.hpp"

namespace materialsPL {

    class GlassMaterial : public core::IMaterial {
    public:
        GlassMaterial(
            std::unique_ptr<core::TextureAccesser> textureAccesser,
            double ior
        );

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

        [[nodiscard]]
        bool isTransparent() const override;

        [[nodiscard]]
        core::Color transparencyColor(const core::HitRecord &hit) const override;

    private:
        std::unique_ptr<core::TextureAccesser> _textureAccesser;
        const core::ITexture *_texturePtr;
        double _ior;

        [[nodiscard]]
        static double reflectance(double cosine, double refractionRatio);
    };

}

#endif // GLASSMATERIAL_HPP
