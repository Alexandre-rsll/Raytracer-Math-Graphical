/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** Scene
*/

#ifndef SCENE_HPP
    #define SCENE_HPP

    #include <memory>
    #include <utility>
    #include <vector>

    #include "core/Camera.hpp"
    #include "core/IEntity.hpp"
    #include "core/ILight.hpp"

namespace core {

    class Scene {
    public:
        explicit Scene() = default;
        explicit Scene(
            const Camera &camera,
             std::vector<std::unique_ptr<IEntity>> entities,
             std::vector<std::unique_ptr<ILight>> lights,
             const Color &ambient = Color()) :
        _camera(camera),
        _entities(std::move(entities)),
        _lights(std::move(lights)),
        _ambient(ambient) {}

        ~Scene() = default;

        [[nodiscard]] const Camera &getCamera() const { return _camera; }
        [[nodiscard]] const std::vector<std::unique_ptr<IEntity>> &getEntities() const { return _entities; }
        [[nodiscard]] const std::vector<std::unique_ptr<ILight>> &getLights() const { return _lights; }
        [[nodiscard]] Color getAmbient() const { return _ambient; }

        [[nodiscard]] bool hit(const Ray &ray, const math::Interval &interval, RayCollision &result) const noexcept;

    private:
        Camera _camera;
        std::vector<std::unique_ptr<IEntity>> _entities;
        std::vector<std::unique_ptr<ILight>> _lights;
        Color _ambient;
    };

    class SceneBuilder {
    public:
        explicit SceneBuilder() = default;
        ~SceneBuilder() = default;

        SceneBuilder &setCamera(const Camera &camera)
        {
            _camera = camera;
            return *this;
        }

        SceneBuilder &addEntity(std::unique_ptr<IEntity> entity)
        {
            _entities.push_back(std::move(entity));
            return *this;
        }

        SceneBuilder &addLight(std::unique_ptr<ILight> light)
        {
            _lights.push_back(std::move(light));
            return *this;
        }

        SceneBuilder &setAmbient(Color ambient)
        {
            ambient.clamp();
            _ambient = ambient;
            return *this;
        }

        Scene build()
        {
            return Scene(_camera, std::move(_entities), std::move(_lights), _ambient);
        }

        std::unique_ptr<Scene> buildUnique()
        {
            return std::make_unique<Scene>(_camera, std::move(_entities), std::move(_lights), _ambient);
        }

    private:
        Camera _camera;
        std::vector<std::unique_ptr<IEntity>> _entities;
        std::vector<std::unique_ptr<ILight>> _lights;
        Color _ambient;
    };
}

#endif //SCENE_HPP