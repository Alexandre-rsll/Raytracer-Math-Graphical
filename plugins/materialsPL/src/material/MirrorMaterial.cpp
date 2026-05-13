/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** MirrorMaterial
*/

#include "material/MirrorMaterial.hpp"

namespace {

    math::Vector3d reflect(
        const math::Vector3d &v,
        const math::Vector3d &n
    )
    {
        return v - 2.0 * v.dot(n) * n;
    }

}

namespace materialsPL {

    MirrorMaterial::MirrorMaterial(
        const core::Color &reflectance
    )
        : _reflectance(reflectance)
    {}

    core::Color MirrorMaterial::emitted(
        const core::HitRecord &hit
    ) const
    {
        (void)hit;
        return core::Color{0.0, 0.0, 0.0};
    }

    bool MirrorMaterial::scatter(
        const core::MaterialContext &ctx,
        core::MaterialSample &sample
    ) const
    {
        const math::Vector3d incident =
            math::Vector3dUtil::normalized(ctx.incomingRay.getDirection());

        const math::Vector3d normal =
            math::Vector3dUtil::normalized(ctx.hit.normal);

        const math::Vector3d reflected =
            math::Vector3dUtil::normalized(reflect(incident, normal));

        if (reflected.dot(normal) <= 0.0) {
            sample.scattered = false;
            return false;
        }

        sample.scatteredRay = core::Ray(
            ctx.hit.point + normal * 0.0001,
            reflected
        );

        sample.attenuation = _reflectance;
        sample.pdf = 1.0;
        sample.scattered = true;
        sample.isSpecular = true;

        return true;
    }

    core::Color MirrorMaterial::evaluate(
        const core::MaterialContext &ctx,
        const math::Vector3d &outDir
    ) const
    {
        (void)ctx;
        (void)outDir;

        return core::Color{0.0, 0.0, 0.0};
    }

    double MirrorMaterial::pdf(
        const core::MaterialContext &ctx,
        const math::Vector3d &outDir
    ) const
    {
        (void)ctx;
        (void)outDir;

        return 0.0;
    }

}
