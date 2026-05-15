/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** FlatColorMaterial
*/

#include "material/FlatMaterial.hpp"

#include <algorithm>
#include <cmath>

#include "core/ITexture.hpp"
#include "core/helper/VectorHelper.hpp"

namespace materialsPL {

    FlatMaterial::FlatMaterial(std::unique_ptr<core::TextureAccesser> textureAccesser)
        : _textureAccesser(std::move(textureAccesser)), _texturePtr(_textureAccesser->ptr())
    {}

    core::Color FlatMaterial::emitted(
        const core::HitRecord &hit
    ) const
    {
        (void)hit;
        return core::Color{0.0, 0.0, 0.0};
    }

    bool FlatMaterial::scatter(
        const core::MaterialContext &ctx,
        core::MaterialSample &sample
    ) const
    {
        const auto normal =
            math::Vector3dUtil::normalized(ctx.hit.normal);

        auto direction = normal + helper::VectorHelper::randomUnitVector();

        if (math::Vector3dUtil::isNearZero(direction))
            direction = normal;

        direction = math::Vector3dUtil::normalized(direction);

        sample.scatteredRay = core::Ray(
            ctx.hit.point + normal * 0.0001,
            direction
        );

        sample.attenuation = _texturePtr->getColor(ctx.hit.u, ctx.hit.v);
        sample.pdf = std::max(0.0, normal.dot(direction)) / M_PI;
        sample.scattered = true;
        sample.isSpecular = false;

        return true;
    }

    core::Color FlatMaterial::evaluate(
        const core::MaterialContext &ctx,
        const math::Vector3d &outDir
    ) const
    {
        const math::Vector3d n =
            math::Vector3dUtil::normalized(ctx.hit.normal);

        const math::Vector3d l =
            math::Vector3dUtil::normalized(outDir);

        const double cosTheta = std::max(0.0, n.dot(l));

        return _texturePtr->getColor(ctx.hit.u, ctx.hit.v) * (cosTheta / M_PI);
    }

    double FlatMaterial::pdf(
        const core::MaterialContext &ctx,
        const math::Vector3d &outDir
    ) const
    {
        const math::Vector3d n =
            math::Vector3dUtil::normalized(ctx.hit.normal);

        const math::Vector3d l =
            math::Vector3dUtil::normalized(outDir);

        const double cosTheta = std::max(0.0, n.dot(l));

        return cosTheta / M_PI;
    }

}
