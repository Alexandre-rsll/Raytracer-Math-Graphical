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
    #include "core/Registries.hpp"

namespace core {
    class IPlugin {
    public:
        virtual ~IPlugin() = default;

        virtual void initialize(cli::CLIManager &cliManager) = 0;
        virtual void load(Registries &registries) = 0;
        virtual void start(IEngineAPI &api) = 0;
        virtual void stop() = 0;
        virtual void waitEnd() = 0;
        [[nodiscard]] virtual bool isFinished() const = 0;

        [[nodiscard]] virtual const std::string &getName() const = 0;
    };

}

#endif //IPLUGIN_HPP