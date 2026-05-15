/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** TransparentMaterial
*/

#ifndef TRANSPARENTMATERIAL_HPP
    #define TRANSPARENTMATERIAL_HPP

#include "core/ITexture.hpp"
#include "core/IMaterial.hpp"

namespace materialsPL {

    class TransparentMaterial : public core::IMaterial {
    public:
        TransparentMaterial(
            std::unique_ptr<core::TextureAccesser> textureAccesser,
            double opacity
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
        double _opacity;
    };

}
#endif // TRANSPARENTMATERIAL_HPP
