/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** FlatColorMaterial
*/

#ifndef RAYTRACER_FLATCOLORMATERIAL_HPP
    #define RAYTRACER_FLATCOLORMATERIAL_HPP

    #include "core/Color.hpp"
    #include "core/IMaterial.hpp"
    #include "math/Vector3X.hpp"

namespace materialsPL {

    class FlatColorMaterial : public core::IMaterial {
    public:
        explicit FlatColorMaterial(const core::Color &color) : _color(color) {}
        ~FlatColorMaterial() override = default;

        [[nodiscard]] core::ScatterResult computeScatter(const math::Vector3d &rayDir, const core::RayCollision &collision) const override;
        [[nodiscard]] core::Color getEmitted() const override;

    private:
        core::Color _color;
    };

}

#endif //RAYTRACER_FLATCOLORMATERIAL_HPP
