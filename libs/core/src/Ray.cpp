/*
** EPITECH PROJECT, 2026
** bsOpenCL
** File description:
** Ray
*/

#include "core/Ray.hpp"

namespace core {
    void HitRecord::setFrontFace(const Ray &ray, const math::Vector3d &outwardNormal) noexcept
    {
        frontFace = ray.getDirection().dot(outwardNormal) < 0;
        normal = frontFace ? outwardNormal : -outwardNormal;

    }
}
