/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** Scene
*/

#ifndef SCENE_HPP
    #define SCENE_HPP

    #include "raytracer/Camera.hpp"
    #include "raytracer/IEntity.hpp"

namespace raytracer {

    class Scene {
    public:
        explicit Scene() = default;
        ~Scene() = default;

        const Camera &getCamera() const { return _camera; }
        const std::vector<std::unique_ptr<IEntity>> &getEntities() const { return _entities; }

        void addEntity(std::unique_ptr<IEntity> entity)
        {
            _entities.push_back(std::move(entity));
        }

    private:
        Camera _camera;
        std::vector<std::unique_ptr<IEntity>> _entities;
    };

}

#endif //SCENE_HPP