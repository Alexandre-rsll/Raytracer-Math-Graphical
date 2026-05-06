/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** IPlugin
*/

#ifndef IPLUGIN_HPP
    #define IPLUGIN_HPP

    #include "IEngineAPI.hpp"
    #include "cli/CLIManager.hpp"
    #include "raytracer/Registries.hpp"

namespace raytracer {
    class IPlugin {
    public:
        virtual ~IPlugin() = default;

        virtual void initialize(const cli::CLIManager &cliManager) = 0;
        virtual void load(Registries &registries) = 0;
        virtual void enable(IEngineAPI &api) = 0;

        [[nodiscard]] virtual const std::string &getName() const = 0;
    };

}

#endif //IPLUGIN_HPP