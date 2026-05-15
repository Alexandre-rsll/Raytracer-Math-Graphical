/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** SfmlPlugin
*/

#ifndef SFMLPLUGIN_HPP
    #define SFMLPLUGIN_HPP

    #include <iostream>
    #include <random>

    #include "core/IPlugin.hpp"
    #include "GUI.hpp"
#include "factory/ImageTextureFactory.hpp"

namespace SfmlPL {

    static const std::string PLUGIN_NAME = "SfmlPL";

    class SfmlPlugin : public core::IPlugin {
    public:
        explicit SfmlPlugin() = default;

        ~SfmlPlugin() override = default;

        void initialize(cli::CLIManager &cliManager) override
        {
            cliManager.registerConfigOption(cli::CLIOptionBuilder()
                .setKey("gui")
                .setReducedKey("g")
                .setDescription("Enable the SFML GUI")
                .setIsOptional(true)
                .setHasValue(false)
                .build()
            );
        }

        void load(core::Registries &registries) override
        {
            registries.getTextureFactoryRegistry().addToRegistry("image", std::make_unique<sfmlPL::ImageTextureFactory>());
        };

        [[nodiscard]] const std::string &getName() const override
        {
            return PLUGIN_NAME;
        }

        void start(core::IEngineAPI &api) override
        {
            if (api.getCLIManager().hasConfig("gui") &&
                api.getCLIManager().getConfig("gui").isDefined) {
                _gui.start(api);
            }
        }

        void stop() override
        {
            _gui.stop();
        }

        void waitEnd() override
        {
            _gui.wait();
        }

        [[nodiscard]] bool isFinished() const override
        {
            return _gui.isFinished();
        }

    private:
        GUI _gui;
    };

}

#endif //SFMLPLUGIN_HPP