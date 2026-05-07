/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** CoreEngine
*/

#ifndef COREENGINE_HPP
    #define COREENGINE_HPP

    #include <thread>

    #include "logger/Logger.hpp"
    #include "raytracer/APluginLibrary.hpp"
    #include "raytracer/IEngineAPI.hpp"
    #include  "raytracer/Scene.hpp"

namespace raytracer {

    class CoreEngineException : public ProgramException {
    public:
        explicit CoreEngineException(const std::string &msg) : ProgramException(msg) {}
        explicit CoreEngineException(const std::string &msg, const std::exception &reason) : ProgramException(msg, reason) {}
    };

    class CoreEngine : public IEngineAPI {
    public:
        explicit CoreEngine() : _canva(1920, 1080) {};
        ~CoreEngine() override;

        void initialize(const std::vector<std::string> &params);
        void loadPlugins(const std::string &folderPath);
        void startPlugins();
        void waitPlugins();
        void run();

        [[nodiscard]] cli::CLIManager &getCLIManager() { return _cliManager; }

        [[nodiscard]] const cli::CLIManager &getCLIManager() const override { return _cliManager; }
        [[nodiscard]] Registries &getRegistries() override { return _registries; }

        [[nodiscard]] const Canva &getCanva() const override { return _canva; }
        [[nodiscard]] Canva &getCanva() override { return  _canva; }

        [[nodiscard]] const Scene &getScene() const override { return _scene; }

    private:
        cli::CLIManager _cliManager;
        Registries _registries;
        std::vector<std::unique_ptr<APluginLibrary>> _plugins;
        Canva _canva;
        logger::Logger _logger;
        Scene _scene;
        std::thread _renderingThread;
    };

}

#endif //COREENGINE_HPP