/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** BVH
*/

#include "core/BVH.hpp"

#include <algorithm>
#include <cmath>
#include <limits>

namespace {

    double axisValue(const math::Point3d &p, int axis)
    {
        if (axis == 0)
            return p.getX();
        if (axis == 1)
            return p.getY();
        return p.getZ();
    }

    double axisValue(const math::Vector3d &v, int axis)
    {
        if (axis == 0)
            return v.getX();
        if (axis == 1)
            return v.getY();
        return v.getZ();
    }

    math::Point3d minPoint(const math::Point3d &a, const math::Point3d &b)
    {
        return {
            std::min(a.getX(), b.getX()),
            std::min(a.getY(), b.getY()),
            std::min(a.getZ(), b.getZ())
        };
    }

    math::Point3d maxPoint(const math::Point3d &a, const math::Point3d &b)
    {
        return {
            std::max(a.getX(), b.getX()),
            std::max(a.getY(), b.getY()),
            std::max(a.getZ(), b.getZ())
        };
    }

    math::AABB surroundingBox(const math::AABB &a, const math::AABB &b)
    {
        return {
            minPoint(a.min, b.min),
            maxPoint(a.max, b.max)
        };
    }

    math::Point3d centerOf(const math::AABB &box)
    {
        return {
            (box.min.getX() + box.max.getX()) * 0.5,
            (box.min.getY() + box.max.getY()) * 0.5,
            (box.min.getZ() + box.max.getZ()) * 0.5
        };
    }

    int longestAxis(const math::AABB &box)
    {
        const double dx = box.max.getX() - box.min.getX();
        const double dy = box.max.getY() - box.min.getY();
        const double dz = box.max.getZ() - box.min.getZ();

        if (dx >= dy && dx >= dz)
            return 0;
        if (dy >= dz)
            return 1;
        return 2;
    }

    bool hitAABB(
        const math::AABB &box,
        const core::Ray &ray,
        const math::Interval &interval
    ) noexcept
    {
        double tMin = interval.getMin();
        double tMax = interval.getMax();

        const auto &origin = ray.getOrigin();
        const auto &direction = ray.getDirection();

        for (int axis = 0; axis < 3; ++axis) {
            const double o = axisValue(origin, axis);
            const double d = axisValue(direction, axis);
            const double bMin = axisValue(box.min, axis);
            const double bMax = axisValue(box.max, axis);

            if (std::fabs(d) < 1e-12) {
                if (o < bMin || o > bMax)
                    return false;
                continue;
            }

            const double invD = 1.0 / d;

            double t0 = (bMin - o) * invD;
            double t1 = (bMax - o) * invD;

            if (invD < 0.0)
                std::swap(t0, t1);

            tMin = std::max(tMin, t0);
            tMax = std::min(tMax, t1);

            if (tMax <= tMin)
                return false;
        }

        return true;
    }

}

namespace core {

    BVH::BVH(const std::vector<std::unique_ptr<IEntity>> &entities)
    {
        _primitives.reserve(entities.size());

        for (const auto &entity : entities) {
            if (!entity)
                continue;

            _primitives.push_back({
                .entity = entity.get(),
                .box = entity->getAABB()
            });
        }

        if (!_primitives.empty()) {
            _nodes.reserve(_primitives.size() * 2);
            _build(0, static_cast<std::uint32_t>(_primitives.size()));
        }
    }

    std::uint32_t BVH::_build(
        std::uint32_t start,
        std::uint32_t end
    )
    {
        const std::uint32_t nodeIndex =
            static_cast<std::uint32_t>(_nodes.size());

        _nodes.emplace_back();

        math::AABB bounds = _primitives[start].box;

        for (std::uint32_t i = start + 1; i < end; ++i)
            bounds = surroundingBox(bounds, _primitives[i].box);

        const std::uint32_t count = end - start;

        Node node;
        node.box = bounds;

        if (count <= 2) {
            node.leaf = true;
            node.start = start;
            node.count = count;
            _nodes[nodeIndex] = node;
            return nodeIndex;
        }

        const int axis = longestAxis(bounds);

        std::sort(
            _primitives.begin() + start,
            _primitives.begin() + end,
            [axis](const Primitive &a, const Primitive &b)
            {
                return axisValue(centerOf(a.box), axis)
                     < axisValue(centerOf(b.box), axis);
            }
        );

        const std::uint32_t mid = start + count / 2;

        node.leaf = false;
        node.left = _build(start, mid);
        node.right = _build(mid, end);

        _nodes[nodeIndex] = node;

        return nodeIndex;
    }

    bool BVH::hit(
        const Ray &ray,
        const math::Interval &interval,
        HitRecord &result
    ) const noexcept
    {
        if (_nodes.empty())
            return false;

        return _hitNode(0, ray, interval, result);
    }

    bool BVH::_hitNode(
        std::uint32_t nodeIndex,
        const Ray &ray,
        const math::Interval &interval,
        HitRecord &result
    ) const noexcept
    {
        const Node &node = _nodes[nodeIndex];

        if (!hitAABB(node.box, ray, interval))
            return false;

        bool hitAnything = false;
        HitRecord tmp;
        double closest = interval.getMax();

        if (node.leaf) {
            for (std::uint32_t i = 0; i < node.count; ++i) {
                const Primitive &primitive = _primitives[node.start + i];

                if (primitive.entity->hit(
                        ray,
                        math::Interval(interval.getMin(), closest),
                        tmp
                    )
                ) {
                    hitAnything = true;
                    closest = tmp.t;
                    result = tmp;
                }
            }

            return hitAnything;
        }

        if (_hitNode(
                node.left,
                ray,
                math::Interval(interval.getMin(), closest),
                tmp
            )
        ) {
            hitAnything = true;
            closest = tmp.t;
            result = tmp;
        }

        if (_hitNode(
                node.right,
                ray,
                math::Interval(interval.getMin(), closest),
                tmp
            )
        ) {
            hitAnything = true;
            closest = tmp.t;
            result = tmp;
        }

        return hitAnything;
    }

}
