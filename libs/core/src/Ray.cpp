/*
** EPITECH PROJECT, 2026
** bsOpenCL
** File description:
** Ray
*/

#include "core/Ray.hpp"

namespace core {
    void RayCollision::setFrontFace(const Ray &ray, const math::Vector3d &outwardNormal) noexcept
    {
        isFrontFace = ray.getDirection().dot(outwardNormal) < 0;
        vecNormal = isFrontFace ? outwardNormal : -outwardNormal;

    }
}
