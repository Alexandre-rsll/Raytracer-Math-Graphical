/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** CoreEngine
*/

#ifndef COREENGINE_HPP
    #define COREENGINE_HPP

    #include "cli/CLIManager.hpp"
    #include "logger/Logger.hpp"
    #include "raytracer/APluginLibrary.hpp"
    #include "raytracer/Registries.hpp"

namespace raytracer {

    class CoreEngine {
    public:
        explicit CoreEngine() = default;
        ~CoreEngine() = default;

        void initialize(const std::vector<std::string> &params);
        void loadPlugins(const std::string &folderPath);
        void run();

        [[nodiscard]] cli::CLIManager &getCLIManager() { return _cliManager; }
    private:
        cli::CLIManager _cliManager;
        Registries _registries;
        std::vector<std::unique_ptr<APluginLibrary>> _plugins;
        logger::Logger _logger;
    };

}

#endif //COREENGINE_HPP