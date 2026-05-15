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

    #include "ITexture.hpp"
    #include "core/BVH.hpp"
    #include "core/Camera.hpp"
    #include "core/IEntity.hpp"
    #include "core/ILight.hpp"
    #include "core/IMaterial.hpp"

namespace core {

    class Scene {
    public:
        explicit Scene() = default;
        explicit Scene(
            const Camera &camera,
             std::vector<std::unique_ptr<IEntity>> entities,
             std::vector<std::unique_ptr<ILight>> lights,
             std::vector<std::unique_ptr<MaterialAccesser>> materials,
             std::vector<std::unique_ptr<TextureAccesser>> textures,
             const Color &bgColor = Color(),
             const Color &ambient = Color()) :
        _camera(camera),
        _entities(std::move(entities)),
        _lights(std::move(lights)),
        _materials(std::move(materials)),
        _textures(std::move(textures)),
        _bgColor(bgColor),
        _ambient(ambient),
        _bvh(_entities) {}

        ~Scene() = default;

        [[nodiscard]] const Camera &getCamera() const { return _camera; }
        [[nodiscard]] const std::vector<std::unique_ptr<IEntity>> &getEntities() const { return _entities; }
        [[nodiscard]] const std::vector<std::unique_ptr<ILight>> &getLights() const { return _lights; }
        [[nodiscard]] Color getAmbient() const { return _ambient; }
        [[nodiscard]] Color getBgColor() const { return _bgColor; }

        [[nodiscard]] bool hit(const Ray &ray, const math::Interval &interval, HitRecord &result) const noexcept;
        [[nodiscard]] bool hitLinear(const Ray &ray, const math::Interval &interval, HitRecord &result) const noexcept;

    private:
        Camera _camera;
        std::vector<std::unique_ptr<IEntity>> _entities;
        std::vector<std::unique_ptr<ILight>> _lights;
        std::remove_reference<std::vector<std::unique_ptr<TAccesser<IMaterial>>> &>::type _materials;
        std::remove_reference<std::vector<std::unique_ptr<TAccesser<ITexture>>> &>::type _textures;
        Color _ambient;
        BVH _bvh;
        Color _bgColor;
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

        SceneBuilder &addTexture(std::unique_ptr<TextureAccesser> texture)
        {
            _textures.push_back(std::move(texture));
            return *this;
        }

        SceneBuilder &addMaterial(std::unique_ptr<MaterialAccesser> material)
        {
            _materials.push_back(std::move(material));
            return *this;
        }

        SceneBuilder &setAmbient(const Color ambient)
        {
            _ambient = ambient;
            return *this;
        }

        SceneBuilder &setBgColor(const Color bgColor)
        {
            _bgColor = bgColor;
            return *this;
        }

        Scene build()
        {
            return Scene(_camera, std::move(_entities), std::move(_lights), std::move(_materials), std::move(_textures), _ambient);
        }

        std::unique_ptr<Scene> buildUnique()
        {
            return std::make_unique<Scene>(_camera, std::move(_entities), std::move(_lights), std::move(_materials), std::move(_textures), _ambient);
        }

    private:
        Camera _camera;
        std::vector<std::unique_ptr<IEntity>> _entities;
        std::vector<std::unique_ptr<ILight>> _lights;
        std::vector<std::unique_ptr<MaterialAccesser>> _materials;
        std::vector<std::unique_ptr<TextureAccesser>> _textures;
        Color _ambient;
        Color _bgColor;
    };
}

#endif //SCENE_HPP