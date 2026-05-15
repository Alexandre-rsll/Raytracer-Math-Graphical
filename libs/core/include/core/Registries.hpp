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
        [[nodiscard]] LightFactoryRegistry &getLightFactory() noexcept  override { return _lightFactoryRegistry; };
        [[nodiscard]] const MaterialFactoryRegistry &getMaterialFactoryRegistry() const noexcept override { return _materialFactoryRegistry; }
        [[nodiscard]] MaterialFactoryRegistry &getMaterialFactoryRegistry() noexcept override { return _materialFactoryRegistry; }
        [[nodiscard]] const TextureFactoryRegistry &getTextureFactoryRegistry() const noexcept override { return _textureFactoryRegistry; }
        [[nodiscard]] TextureFactoryRegistry &getTextureFactoryRegistry() noexcept override { return _textureFactoryRegistry; }

        void clear()
        {
            _entityFactoryRegistry.clear();
            _rendererRegistry.clear();
            _lightFactoryRegistry.clear();
            _materialFactoryRegistry.clear();
            _textureFactoryRegistry.clear();
        }

    private:
        EntityFactoryRegistry _entityFactoryRegistry;
        RendererRegistry _rendererRegistry;
        LightFactoryRegistry _lightFactoryRegistry;
        MaterialFactoryRegistry _materialFactoryRegistry;
        TextureFactoryRegistry _textureFactoryRegistry;

        logger::Logger _logger;
    };
}

#endif //REGISTRIES_HPP