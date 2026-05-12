/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** IMaterial
*/

#ifndef RAYTRACER_IMATERIAL_HPP
    #define RAYTRACER_IMATERIAL_HPP

    #include <vector>

    #include "math/Vector3X.hpp"
    #include "core/Color.hpp"

namespace core {
    struct RayCollision;
    class Ray;

    struct ScatterResult {
        std::vector<Ray> rays;

        Color attenuation;

        bool absorb = false;
    };

    class IMaterial {
    public:
        virtual ~IMaterial() = default;

        [[nodiscard]] virtual ScatterResult computeScatter(const math::Vector3d &rayDir, const RayCollision &collision) const = 0;

        [[nodiscard]] virtual Color getEmitted() const
        {
            return Color(0,0,0);
        }
    };

}

#endif //RAYTRACER_IMATERIAL_HPP
