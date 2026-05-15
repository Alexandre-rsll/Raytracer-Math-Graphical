/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** Scene
*/

#include "core/Scene.hpp"

namespace core {
    bool Scene::hit(const Ray &ray, const math::Interval &interval, HitRecord &result) const noexcept
    {
        if (_entities.size() < 32)
            return hitLinear(ray, interval, result);

        return _bvh.hit(ray, interval, result);
    }

    bool Scene::hitLinear(
        const Ray &ray,
        const math::Interval &interval,
        HitRecord &result
    ) const noexcept
    {
        bool hitAnything = false;
        HitRecord tmp;
        double closest = interval.getMax();

        for (const auto &entity : _entities) {
            if (entity->hit(ray, math::Interval(interval.getMin(), closest), tmp)) {
                hitAnything = true;
                closest = tmp.t;
                result = tmp;
            }
        }

        return hitAnything;
    }
}
