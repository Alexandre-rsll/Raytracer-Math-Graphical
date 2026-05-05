/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** Registries
*/

#ifndef REGISTRIES_HPP
    #define REGISTRIES_HPP

    #include <iostream>

    #include "helper/TypeNameHelper.hpp"
    #include "logger/Logger.hpp"
    #include "raytracer/IEntityFactory.hpp"
    #include "raytracer/IRenderer.hpp"
    #include "raytracer/Registry.hpp"

namespace raytracer {

    using EntityFactoryRegistry = Registry<IEntityFactory>;
    using RendererRegistry = Registry<IRenderer>;

    class Registries {
    public:
        Registries() : _logger(logger::classicOut)
        {
            _logger.debug() << "Registries created !" << std::endl;
        };
        ~Registries()
        {
            _logger.debug() << "Registries destructed !" << std::endl;

        };

        EntityFactoryRegistry &getEntityFactoryRegistry() noexcept { return _entityFactoryRegistry; };
        RendererRegistry &getRendererRegistry() noexcept { return _rendererRegistry; };

    private:
        EntityFactoryRegistry _entityFactoryRegistry;
        RendererRegistry _rendererRegistry;

        logger::Logger _logger;
    };
}

#endif //REGISTRIES_HPP