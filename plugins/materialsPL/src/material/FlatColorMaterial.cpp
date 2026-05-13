/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** FlatColorMaterial
*/

#include "material/FlatColorMaterial.hpp"

#include <algorithm>
#include <cmath>

#include "core/helper/VectorHelper.hpp"

namespace materialsPL {

    FlatColorMaterial::FlatColorMaterial(const core::Color &color)
        : _albedo(color)
    {}

    core::Color FlatColorMaterial::emitted(
        const core::HitRecord &hit
    ) const
    {
        (void)hit;
        return core::Color{0.0, 0.0, 0.0};
    }

    bool FlatColorMaterial::scatter(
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

        sample.attenuation = _albedo;
        sample.pdf = std::max(0.0, normal.dot(direction)) / M_PI;
        sample.scattered = true;
        sample.isSpecular = false;

        return true;
    }

    core::Color FlatColorMaterial::evaluate(
        const core::MaterialContext &ctx,
        const math::Vector3d &outDir
    ) const
    {
        const math::Vector3d n =
            math::Vector3dUtil::normalized(ctx.hit.normal);

        const math::Vector3d l =
            math::Vector3dUtil::normalized(outDir);

        const double cosTheta = std::max(0.0, n.dot(l));

        return _albedo * (cosTheta / M_PI);
    }

    double FlatColorMaterial::pdf(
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
