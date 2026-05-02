/*
** EPITECH PROJECT, 2026
** bsOpenCL
** File description:
** Ray
*/

#include "raytracer/Ray.hpp"

namespace raytracer {
    void RayCollision::setFrontFace(const Ray &ray, const math::Vector3d &outwardNormal) noexcept
    {

        isFrontFace = ray.getDirection().dot(outwardNormal) < 0;
        vecNormal = isFrontFace ? outwardNormal : -outwardNormal;

    }
}
