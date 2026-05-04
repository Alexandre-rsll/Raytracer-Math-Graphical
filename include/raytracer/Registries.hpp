/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** Registries
*/

#ifndef REGISTRIES_HPP
    #define REGISTRIES_HPP

    #include "raytracer/IEntityFactory.hpp"
    #include "raytracer/IRenderer.hpp"
    #include "raytracer/Registry.hpp"

namespace raytracer {

    using EntityFactoryRegistry = Registry<IEntityFactory>;
    using RendererRegistry = Registry<IRenderer>;

    class Registries {
    public:
        Registries() = default;
        ~Registries() = default;

        EntityFactoryRegistry &getEntityFactoryRegistry() noexcept { return _entityFactoryRegistry; };
        RendererRegistry &getRendererRegistry() noexcept { return _rendererRegistry; };

    private:
        EntityFactoryRegistry _entityFactoryRegistry;
        RendererRegistry _rendererRegistry;
    };
}

#endif //REGISTRIES_HPP