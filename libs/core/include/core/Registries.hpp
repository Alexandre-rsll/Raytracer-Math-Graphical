/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** Registries
*/

#ifndef REGISTRIES_HPP
    #define REGISTRIES_HPP

    #include <iostream>

    #include "core/ILightFactory.hpp"
    #include "helper/TypeNameHelper.hpp"
    #include "logger/Logger.hpp"
    #include "core/IRenderer.hpp"
    #include "core/ISceneParserRegistries.hpp"

namespace core {


    using RendererRegistry = Registry<IRenderer>;

    class Registries : public ISceneParserRegistries {
    public:
        Registries() : _logger(logger::classicOut)
        {
            _logger.debug() << "Registries created !" << std::endl;
        };

        ~Registries() override
        {
            _logger.debug() << "Registries destructed !" << std::endl;
        };

        [[nodiscard]] EntityFactoryRegistry &getEntityFactoryRegistry() noexcept override { return _entityFactoryRegistry; };
        [[nodiscard]] const EntityFactoryRegistry &getEntityFactoryRegistry() const noexcept override { return _entityFactoryRegistry; };
        [[nodiscard]] RendererRegistry &getRendererRegistry() noexcept { return _rendererRegistry; };
        [[nodiscard]] const LightFactoryRegistry &getLightFactory() const noexcept override { return _lightFactoryRegistry; };
        [[nodiscard]] LightFactoryRegistry &getLightFactory() noexcept  override{ return _lightFactoryRegistry; };

        void clear()
        {
            _entityFactoryRegistry.clear();
            _rendererRegistry.clear();
            _lightFactoryRegistry.clear();
        }

    private:
        EntityFactoryRegistry _entityFactoryRegistry;
        RendererRegistry _rendererRegistry;
        LightFactoryRegistry _lightFactoryRegistry;

        logger::Logger _logger;
    };
}

#endif //REGISTRIES_HPP