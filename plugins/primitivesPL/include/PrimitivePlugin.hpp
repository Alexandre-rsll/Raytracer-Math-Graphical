/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** PrimitivePlugin
*/

#ifndef PRIMITIVEPLUGIN_HPP
    #define PRIMITIVEPLUGIN_HPP

    #include <iostream>

    #include "raytracer/IPlugin.hpp"

namespace primitivePL {

    static const std::string PLUGIN_NAME = "PrimitivePL";

    class PrimitivePlugin : public raytracer::IPlugin {
        void load(raytracer::Registries &registries) override
        {
            std::cout << "PRIMITIVE PLUGIN" <<std::endl;
        };
        void initialize(cli::CLIManager &cliManager) override {}

        [[nodiscard]] const std::string &getName() const override
        {
            return PLUGIN_NAME;
        }
        void start(raytracer::IEngineAPI &api) override {}

        void stop() override {};

        void waitEnd() override {};
    };

}

#endif //PRIMITIVEPLUGIN_HPP