/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** TransparentMaterial
*/

#include "material/TransparentMaterial.hpp"

#include <algorithm>
#include <cmath>

#include "core/helper/VectorHelper.hpp"

namespace materialsPL {

    TransparentMaterial::TransparentMaterial(
        std::unique_ptr<core::TextureAccesser> textureAccesser,
        const double opacity) :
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

        sample.attenuation = core::Color(
            1.0 - _opacity,
            1.0 - _opacity,
            1.0 - _opacity
        );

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
        const math::Vector3d n =
            math::Vector3dUtil::normalized(ctx.hit.normal);

        const math::Vector3d l =
            math::Vector3dUtil::normalized(outDir);

        const double cosTheta = std::max(0.0, n.dot(l));

        return _texturePtr->getColor(ctx.hit.u, ctx.hit.v)
            * (_opacity * cosTheta / M_PI);
    }

    double TransparentMaterial::pdf(
        const core::MaterialContext &ctx,
        const math::Vector3d &outDir
    ) const
    {
        (void)ctx;
        (void)outDir;

        return 1.0;
    }

}
