/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** CoreEngine
*/

#include <filesystem>

#include "core/CoreEngine.hpp"
#include "../include/core/dlib/PluginLibraryFactory.hpp"

namespace core {
    CoreEngine::~CoreEngine()
    {
        _registries.clear();
        for (const auto &pluginLibrary : _plugins) {
            pluginLibrary->unload();
        }
    }

    void CoreEngine::initialize(const std::vector<std::string> &params)
    {
        for (const auto &pluginLibrary : _plugins) {
            IPlugin &plugin = pluginLibrary->getInstance();
            try {
                _logger.info() << "Initializing '" << plugin.getName() << "'..." << std::endl;
                plugin.initialize(_cliManager);
                _logger.info() << "'" << plugin.getName() << "' initialized" << std::endl;

            } catch (const std::exception &e) {
                _logger.error() << "Impossible to initialize the '" << plugin.getName() << "' plugin because : " << e.what() << std::endl;
            }
        }
        _cliManager.parse(params);
    }

    void CoreEngine::loadPlugins(const std::string &folderPath)
    {
        try {
            for (const auto &entry : std::filesystem::directory_iterator(folderPath)) {
                if (entry.path().extension() != LIB_EXTENSION) {
                    continue;
                }
                try {
                    _logger.info() << "Plugin's Library " << entry.path() << " loading..." << std::endl;
                    std::unique_ptr<APluginLibrary> library = PluginLibraryFactory::buildForDistrib();
                    library->load(entry.path());
                    _plugins.push_back(std::move(library));
                    _logger.info() << "Plugin's Library " << entry.path() << " loaded !" << std::endl;
                    _logger.info() << "Creating instance of the plugin at " << entry.path() << "..." << std::endl;
                    IPlugin &plugin = _plugins.back()->getInstance();
                    _logger.info() << "Instance of the '" << plugin.getName() << "' plugin created !" << std::endl;

                } catch (const std::exception &e) {
                    _logger.error() << "Impossible to create the " << entry.path() << " plugin instance because: " << e.what() << std::endl;
                }
            }
        } catch (std::exception &e) {
            _logger.error() << "Impossible to find plugins in '" << folderPath << "' because : " << e.what() << std::endl;       }

    }

    void CoreEngine::startPlugins()
    {
        for (const auto &pluginLibrary : _plugins) {
            IPlugin &plugin = pluginLibrary->getInstance();
            try {
                _logger.info() << "Enabling '" << plugin.getName() << "'..." << std::endl;
                plugin.load(_registries);
                plugin.start(*this);
                _logger.info() << "'" << plugin.getName() << "' enabled" << std::endl;

            } catch (const std::exception &e) {
                _logger.error() << "Impossible to enable the '" << plugin.getName() << "' plugin because : " << e.what() << std::endl;
            }
        }
    }

    void CoreEngine::run()
    {
        const cli::CLIOptionConfig &conf = _cliManager.getConfig("renderer");

        _logger.info() << "Extracting '" << conf.value.value() << "' renderer..." << std::endl;
        if (!_registries.getRendererRegistry().haveInRegistry(conf.value.value())) {
            _logger.error() << "Impossible to get '" << conf.value.value() << "' renderer from the registry." << std::endl;
            throw CoreEngineException("Impossible to get '" + conf.value.value() + "' renderer from the registry.");
        }
        IRenderer &renderer = _registries.getRendererRegistry().get(conf.value.value());
        _logger.info() << "'" << conf.value.value() << "' renderer extracted !" << std::endl;
        _renderingThread = std::thread(&IRenderer::render, std::ref(renderer), std::ref(_scene), std::ref(_canva));

        _logger.info() << "'" << conf.value.value() << "' rendering thread started !" << std::endl;
    }

    bool CoreEngine::arePluginsFinished() const {
        for (const auto &pluginLibrary : _plugins) {
            IPlugin &plugin = pluginLibrary->getInstance();

            if (!plugin.isFinished()) {
                return false;
            }
        }
        return true;
    }

    void CoreEngine::waitPlugins()
    {
        for (const auto &pluginLibrary : _plugins) {
            IPlugin &plugin = pluginLibrary->getInstance();
            try {
                _logger.info() << "Waiting '" << plugin.getName() << "' to finish..." << std::endl;
                plugin.waitEnd();
                _logger.info() << "'" << plugin.getName() << "' finished." << std::endl;

            } catch (const std::exception &e) {
                _logger.error() << "Impossible to wait the '" << plugin.getName() << "' plugin because : " << e.what() << std::endl;
            }
        }
    }

    std::future<void> CoreEngine::runOnMainThread(std::function<void()> fn) {
        auto promise = std::make_shared<std::promise<void>>();

        auto future = promise->get_future();

        std::lock_guard lock(_mainThreadQueueMutex);

        _mainThreadQueue.push(
            [fn, promise]()
            {
                fn();
                promise->set_value();
            }
        );
        return future;
    }

    void CoreEngine::processMainThreadTasks() {
        std::queue<std::function<void()>> tasks;

        {
            std::lock_guard lock(_mainThreadQueueMutex);
            std::swap(tasks, _mainThreadQueue);
        }

        while (!tasks.empty())
        {
            try {
                tasks.front()();
            } catch (const std::exception &e) {
                _logger.error() << "Exception thrown by task executed on main thread because: " << e.what() << std::endl;
            }
            tasks.pop();
        }
    }
}
