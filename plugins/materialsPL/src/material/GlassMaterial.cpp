/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** GlassMaterial
*/


#include <algorithm>
#include <cmath>

#include "material/GlassMaterial.hpp"
#include "core/helper/VectorHelper.hpp"

namespace materialsPL {

    GlassMaterial::GlassMaterial(
        std::unique_ptr<core::TextureAccesser> textureAccesser,
        double ior
    )
        : _textureAccesser(std::move(textureAccesser)),
          _texturePtr(_textureAccesser->ptr()),
          _ior(ior)
    {}

    static math::Vector3d reflect(
        const math::Vector3d &v,
        const math::Vector3d &n
    )
    {
        return v - n * 2.0 * v.dot(n);
    }

    static math::Vector3d refract(
        const math::Vector3d &uv,
        const math::Vector3d &n,
        double etaiOverEtat
    )
    {
        const double cosTheta = std::min((-uv).dot(n), 1.0);

        const math::Vector3d rOutPerp =
            (uv + n * cosTheta) * etaiOverEtat;

        const math::Vector3d rOutParallel =
            n * -std::sqrt(std::fabs(1.0 - math::Vector3dUtil::lengthSquared(rOutPerp)));

        return rOutPerp + rOutParallel;
    }

    double GlassMaterial::reflectance(double cosine, double refractionRatio)
    {
        double r0 = (1.0 - refractionRatio) / (1.0 + refractionRatio);
        r0 = r0 * r0;

        return r0 + (1.0 - r0) * std::pow(1.0 - cosine, 5.0);
    }

    bool GlassMaterial::scatter(
        const core::MaterialContext &ctx,
        core::MaterialSample &sample
    ) const
    {
        const math::Vector3d unitDirection = math::Vector3dUtil::normalized(ctx.incomingRay.getDirection());
        const bool frontFace = unitDirection.dot(ctx.hit.normal) < 0.0;
        const math::Vector3d normal = frontFace ? ctx.hit.normal : -ctx.hit.normal;

        const double refractionRatio = frontFace ? (1.0 / _ior) : _ior;
        const double cosTheta = std::min((-unitDirection).dot(normal), 1.0);
        const double sinTheta = std::sqrt(1.0 - cosTheta * cosTheta);
        const bool cannotRefract = refractionRatio * sinTheta > 1.0;

        math::Vector3d direction;

        if (
            cannotRefract ||
            reflectance(cosTheta, refractionRatio)
                > helper::VectorHelper::randomDouble(0.0, 1.0)
        ) {
            direction = reflect(unitDirection, normal);
        } else {
            direction = refract(unitDirection, normal, refractionRatio);
        }

        direction = math::Vector3dUtil::normalized(direction);

        sample.scatteredRay = core::Ray(
            ctx.hit.point + direction * 0.001,
            direction
        );

        sample.attenuation = _texturePtr->getColor(ctx.hit.u, ctx.hit.v);
        sample.pdf = 1.0;
        sample.scattered = true;
        sample.isSpecular = true;

        return true;
    }

    core::Color GlassMaterial::evaluate(
        const core::MaterialContext &ctx,
        const math::Vector3d &outDir
    ) const
    {
        (void)ctx;
        (void)outDir;

        return core::Color(0.0, 0.0, 0.0);
    }

    double GlassMaterial::pdf(
        const core::MaterialContext &ctx,
        const math::Vector3d &outDir
    ) const
    {
        (void)ctx;
        (void)outDir;

        return 0.0;
    }

    bool GlassMaterial::isTransparent() const
    {
        return true;
    }

    core::Color GlassMaterial::transparencyColor(const core::HitRecord &hit) const
    {
        return _texturePtr->getColor(hit.u, hit.v);
    }

}
