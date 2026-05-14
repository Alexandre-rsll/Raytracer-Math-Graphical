/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** CoreEngine
*/

#ifndef COREENGINE_HPP
    #define COREENGINE_HPP

    #include <queue>
    #include <thread>

    #include "core/IEngineAPI.hpp"
    #include "core/Scene.hpp"
    #include "core/SceneParser.hpp"
    #include "core/dlib/APluginLibrary.hpp"
    #include "logger/Logger.hpp"

namespace core {

    class CoreEngineException : public ProgramException {
    public:
        explicit CoreEngineException(const std::string &msg) : ProgramException(msg) {}
        explicit CoreEngineException(const std::string &msg, const std::exception &reason) : ProgramException(msg, reason) {}
    };

    class CoreEngine : public IEngineAPI {
    public:
        explicit CoreEngine() : _canva(1920, 1080), _sceneParser(_registries) {};
        ~CoreEngine() override;

        [[nodiscard]]
        bool initialize(const std::vector<std::string> &params);
        void loadPlugins(const std::string &folderPath);
        void startPlugins();
        bool arePluginsFinished() const;
        void waitPlugins();
        void run();

        [[nodiscard]] cli::CLIManager &getCLIManager() { return _cliManager; }

        [[nodiscard]] const cli::CLIManager &getCLIManager() const override { return _cliManager; }
        [[nodiscard]] Registries &getRegistries() override { return _registries; }

        [[nodiscard]] const Canva &getCanva() const override { return _canva; }
        [[nodiscard]] Canva &getCanva() override { return  _canva; }

        [[nodiscard]] const Scene &getScene() const override { return _scene; }

        [[nodiscard]] SceneParser &getSceneParser() { return _sceneParser; }
        [[nodiscard]] const SceneParser &getSceneParser() const { return _sceneParser; }

        std::future<void> runOnMainThread(std::function<void()> fn) override;

        void processMainThreadTasks();

    private:
        cli::CLIManager _cliManager;
        std::vector<std::unique_ptr<APluginLibrary>> _plugins;
        Registries _registries;
        Canva _canva;
        logger::Logger _logger;
        Scene _scene;
        std::thread _renderingThread;
        std::queue<std::function<void()>> _mainThreadQueue;
        std::mutex _mainThreadQueueMutex;
        SceneParser _sceneParser;
    };

}

#endif //COREENGINE_HPP