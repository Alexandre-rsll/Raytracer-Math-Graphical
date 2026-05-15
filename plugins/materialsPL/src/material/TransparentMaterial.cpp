/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** TransparentMaterial
*/

#include "material/TransparentMaterial.hpp"

#include <algorithm>
#include <cmath>

namespace materialsPL {

    TransparentMaterial::TransparentMaterial(
        std::unique_ptr<core::TextureAccesser> textureAccesser,
        const double opacity
    ) :
        _textureAccesser(std::move(textureAccesser)),
        _texturePtr(_textureAccesser->ptr()),
        _opacity(std::clamp(opacity, 0.0, 1.0))
    {
    }

    bool TransparentMaterial::scatter(
        const core::MaterialContext &ctx,
        core::MaterialSample &sample
    ) const
    {
        const math::Vector3d direction =
            math::Vector3dUtil::normalized(ctx.incomingRay.getDirection());

        sample.scatteredRay = core::Ray(
            ctx.hit.point + direction * 0.001,
            direction
        );

        const core::Color tint = _texturePtr->getColor(ctx.hit.u, ctx.hit.v);

        sample.attenuation =
            core::Color(1.0, 1.0, 1.0) * (1.0 - _opacity)
            + tint * _opacity;

        sample.pdf = 1.0;
        sample.scattered = true;
        sample.isSpecular = true;

        return true;
    }

    core::Color TransparentMaterial::evaluate(
        const core::MaterialContext &ctx,
        const math::Vector3d &outDir
    ) const
    {
        (void)ctx;
        (void)outDir;

        return core::Color(0.0, 0.0, 0.0);
    }

    double TransparentMaterial::pdf(
        const core::MaterialContext &ctx,
        const math::Vector3d &outDir
    ) const
    {
        (void)ctx;
        (void)outDir;

        return 0.0;
    }

    bool TransparentMaterial::isTransparent() const
    {
        return _opacity < 1.0;
    }

    core::Color TransparentMaterial::transparencyColor(
        const core::HitRecord &hit
    ) const
    {
        const core::Color tint = _texturePtr->getColor(hit.u, hit.v);

        return core::Color(1.0, 1.0, 1.0) * (1.0 - _opacity)
            + tint * _opacity;
    }

}
