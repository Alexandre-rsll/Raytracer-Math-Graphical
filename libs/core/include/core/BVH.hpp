/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** BVH
*/

#ifndef RAYTRACER_BVH_HPP
#define RAYTRACER_BVH_HPP

    #include <vector>
    #include <memory>
    #include <cstdint>

    #include "core/IEntity.hpp"
    #include "math/AABB.hpp"

namespace core {

    class BVH {
    public:
        explicit BVH() = default;
        explicit BVH(const std::vector<std::unique_ptr<IEntity>> &entities);

        [[nodiscard]]
        bool hit(
            const Ray &ray,
            const math::Interval &interval,
            HitRecord &result
        ) const noexcept;

    private:
        struct Primitive {
            const IEntity *entity = nullptr;
            math::AABB box;
        };

        struct Node {
            math::AABB box;
            std::uint32_t left = 0;
            std::uint32_t right = 0;
            std::uint32_t start = 0;
            std::uint32_t count = 0;
            bool leaf = false;
        };

        std::vector<Primitive> _primitives;
        std::vector<Node> _nodes;

        std::uint32_t _build(std::uint32_t start, std::uint32_t end);

        [[nodiscard]]
        bool _hitNode(
            std::uint32_t nodeIndex,
            const Ray &ray,
            const math::Interval &interval,
            HitRecord &result
        ) const noexcept;
    };

}

#endif // RAYTRACER_BVH_HPP
