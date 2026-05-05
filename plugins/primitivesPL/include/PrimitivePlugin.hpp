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

    class PrimitivePlugin : public raytracer::IPlugin{
        void load(raytracer::Registries &registries) override
        {
            std::cout << "PRIMITIVE PLUGIN" <<std::endl;
        };
        void initialize(const cli::CLIManager &cliManager) override {};
    };

}

#endif //PRIMITIVEPLUGIN_HPP