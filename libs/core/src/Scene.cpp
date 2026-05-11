/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** Scene
*/

#include "core/Scene.hpp"

#include <iostream>

namespace core {
    bool Scene::hit(const Ray &ray, const math::Interval &interval, RayCollision &result) const noexcept
    {
        bool hitAnything = false;
        RayCollision tmp;

        double closest = interval.getMax();

        for (const auto &entity : _entities)
        {
            if (entity->hit(
                ray,
                math::Interval(interval.getMin(), closest),
                tmp))
            {

                hitAnything = true;
                closest = tmp.t;
                result = tmp;
            }
        }
        return hitAnything;
    }
}
