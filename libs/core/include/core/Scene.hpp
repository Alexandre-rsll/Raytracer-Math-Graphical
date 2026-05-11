/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** Scene
*/

#ifndef SCENE_HPP
    #define SCENE_HPP

    #include <vector>

    #include "core/Camera.hpp"
    #include "core/IEntity.hpp"

namespace core {

    class Scene {
    public:
        explicit Scene() = default;
        ~Scene() = default;

        [[nodiscard]] const Camera &getCamera() const { return _camera; }

        void setCamera(const Camera &camera) { _camera = camera; }

        [[nodiscard]] const std::vector<std::unique_ptr<IEntity>> &getEntities() const { return _entities; }
        void registerEntity(std::unique_ptr<IEntity> entity) { _entities.push_back(std::move(entity)); }

        void addEntity(std::unique_ptr<IEntity> entity)
        {
            _entities.emplace_back(std::move(entity));
        }

    private:
        Camera _camera;
        std::vector<std::unique_ptr<IEntity>> _entities;
    };

}

#endif //SCENE_HPP