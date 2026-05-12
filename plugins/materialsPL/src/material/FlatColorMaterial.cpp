/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** FlatColorMaterial
*/

#include "material/FlatColorMaterial.hpp"

#include "core/Ray.hpp"
#include "math/Vector3X.hpp"

namespace materialsPL {
    core::ScatterResult FlatColorMaterial::computeScatter(const math::Vector3d &rayDir, const core::RayCollision &collision) const
    {
        core::ScatterResult result;
        result.absorb = true;
        result.attenuation = core::Color(1, 1, 1) - _color;
        return result;
    }

    core::Color FlatColorMaterial::getEmitted() const
    {
        return _color;
    }
}
