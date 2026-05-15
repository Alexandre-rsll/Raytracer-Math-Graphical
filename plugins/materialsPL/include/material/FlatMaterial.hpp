/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** FlatMaterial
*/
#ifndef RAYTRACER_FLATMATERIAL_HPP
    #define RAYTRACER_FLATMATERIAL_HPP

    #include "core/IMaterial.hpp"
    #include "core/ITexture.hpp"

namespace materialsPL {

    class FlatMaterial : public core::IMaterial {
    public:
        explicit FlatMaterial(std::unique_ptr<core::TextureAccesser> textureAccesser);

        ~FlatMaterial() override = default;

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
        std::unique_ptr<core::TextureAccesser> _textureAccesser;
        const core::ITexture *_texturePtr;
    };

}

#endif // RAYTRACER_FLATMATERIAL_HPP