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
    #include <thread>
    #include <SFML/Graphics/RenderWindow.hpp>
    #include <SFML/Graphics/Texture.hpp>
    #include <SFML/Window/Event.hpp>
    #include <SFML/Graphics/Sprite.hpp>

    #include "raytracer/IPlugin.hpp"
    #include "GUI.hpp"

namespace SfmlPL {

    static const std::string PLUGIN_NAME = "SfmlPL";

    class SfmlPlugin : public raytracer::IPlugin {
    public:
        explicit SfmlPlugin() = default;

        ~SfmlPlugin() override = default;

        void initialize(cli::CLIManager &cliManager) override
        {
            cliManager.registerConfigOption(cli::CLIOptionBuilder()
                .setKey("gui")
                .setReducedKey("g")
                .setIsOptional(true)
                .setHasValue(false)
                .build()
            );
        }

        void load(raytracer::Registries &registries) override
        {
            std::cout << "SFML PLUGIN" <<std::endl;
        };

        [[nodiscard]] const std::string &getName() const override
        {
            return PLUGIN_NAME;
        }

        void start(raytracer::IEngineAPI &api) override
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
    private:
        GUI _gui;
    };

}

#endif //SFMLPLUGIN_HPP