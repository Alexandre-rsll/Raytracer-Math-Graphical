/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** IMaterial
*/

#ifndef RAYTRACER_IMATERIAL_HPP
    #define RAYTRACER_IMATERIAL_HPP

#include "TAccesser.hpp"
    #include "core/Color.hpp"
    #include "core/Ray.hpp"

namespace core {

    struct ScatterResult {
        Ray scatteredRay;
        Color attenuation = Color(1.0, 1.0, 1.0);
        double pdf = 1.0;
        bool scattered = false;
        bool isSpecular = false;
    };

    struct MaterialSample {
        Ray scatteredRay;
        Color attenuation;
        double pdf = 1.0;
        bool scattered = false;
        bool isSpecular = false;
    };

    struct MaterialContext {
        const Ray &incomingRay;
        const HitRecord &hit;
    };

    class IMaterial {
    public:
        virtual ~IMaterial() = default;

        [[nodiscard]]
        virtual Color emitted(const HitRecord &hit) const
        {
            return Color{};
        }

        [[nodiscard]]
        virtual bool scatter(
            const MaterialContext &ctx,
            MaterialSample &sample
        ) const = 0;

        [[nodiscard]]
        virtual Color evaluate(
            const MaterialContext &ctx,
            const math::Vector3d &outDir
        ) const
        {
            return Color{};
        }

        [[nodiscard]]
        virtual double pdf(
            const MaterialContext &ctx,
            const math::Vector3d &outDir
        ) const
        {
            return 0.0;
        }

        [[nodiscard]]
        virtual bool isTransparent() const
        {
            return false;
        }

        [[nodiscard]]
        virtual Color transparencyColor(const HitRecord &hit) const
        {
            (void)hit;
            return Color(0.0, 0.0, 0.0);
        }
    };

    using MaterialAccesser = TAccesser<IMaterial>;
}

#endif //RAYTRACER_IMATERIAL_HPP
