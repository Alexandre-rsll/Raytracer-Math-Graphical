/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** CoreEngine
*/

#include "raytracer/CoreEngine.hpp"

#include <filesystem>

#include "raytracer/PluginLibraryFactory.hpp"

namespace raytracer {
    void CoreEngine::initialize(const std::vector<std::string> &params)
    {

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
                    _logger.info() << "Plugin " << entry.path() << " loading..." << std::endl;
                    IPlugin &plugin = _plugins.back()->getInstance();
                    plugin.load(_registries);
                    _logger.info() << "Plugin " << entry.path() << " loaded !" << std::endl;
                    _logger.info() << "Plugin " << entry.path() << " initializing..." << std::endl;
                    plugin.initialize(_cliManager);
                    _logger.info() << "Plugin " << entry.path() << " initialized !" << std::endl;

                } catch (const std::exception &e) {
                    _logger.error() << "Impossible to load the " << entry.path() << " plugin because: " << e.what() << std::endl;
                }
            }
        } catch (std::exception &e) {
            _logger.error() << "Impossible to find plugins in '" << folderPath << "' because : " << e.what() << std::endl;       }

    }
}
