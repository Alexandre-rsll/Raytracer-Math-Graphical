/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** TexturesPlugin
*/

#ifndef TEXTURESPLUGIN_HPP
    #define TEXTURESPLUGIN_HPP

    #include "core/IPlugin.hpp"
#include "factory/CheckerTextureFactory.hpp"
#include "factory/ColorTextureFactory.hpp"

namespace texturesPL {

    static const std::string PLUGIN_NAME = "TexturesPL";

    class TexturesPlugin : public core::IPlugin {
    public:
        explicit TexturesPlugin() = default;

        ~TexturesPlugin() override = default;

        void initialize(cli::CLIManager &cliManager) override
        {
        }

        void load(core::Registries &registries) override
        {
            registries.getTextureFactoryRegistry().addToRegistry("color", std::make_unique<ColorTextureFactory>());
            registries.getTextureFactoryRegistry().addToRegistry("checker", std::make_unique<CheckerTextureFactory>());
        };

        [[nodiscard]] const std::string &getName() const override
        {
            return PLUGIN_NAME;
        }

        void start(core::IEngineAPI &api) override
        {
        }

        void stop() override
        {
        }

        void waitEnd() override
        {
        }

        [[nodiscard]] bool isFinished() const override
        {
            return true;
        }
    };

}

#endif //TEXTURESPLUGIN_HPP