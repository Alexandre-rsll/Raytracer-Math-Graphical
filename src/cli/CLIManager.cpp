/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** CLIManager
*/

#include "cli/CLIManager.hpp"

namespace cli {
    const CLIOptionConfig &CLIManager::getConfig(const std::string &key) const
    {
        return _results.at(key);
    }

    bool CLIManager::hasConfig(const std::string &key) const
    {
        return _results.contains(key);
    }

    void CLIManager::parse(const std::vector<std::string> &params)
    {
        //TODO Orion
        (void) params;
    }

    void CLIManager::registerConfigOption(const CLIOption &configOption)
    {
        _options.push_back(configOption);
        _logger.info() << "config option '" << configOption.key << "' registered." << std::endl;
    }
}
