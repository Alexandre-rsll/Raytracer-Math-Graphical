/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** CLIManager
*/

#ifndef CLIMANAGER_HPP
    #define CLIMANAGER_HPP

    #include <unordered_map>
    #include <vector>

    #include "ProgramException.hpp"
    #include "cli/CLIOption.hpp"
    #include "cli/CLIOptionConfig.hpp"
    #include "logger/Logger.hpp"

namespace cli {

    class CLIManagerException : public ProgramException {
    public:
        explicit CLIManagerException(const std::string &msg) : ProgramException(msg) {}
        explicit CLIManagerException(const std::string &msg, const std::exception &reason) : ProgramException(msg, reason) {}
    };

    class CLIManager {
    public:
        explicit CLIManager() : _logger(logger::classicOut) {};
        ~CLIManager() = default;

        void registerConfigOption(const CLIOption &configOption);
        void parse(const std::vector<std::string> &params);
        bool hasConfig(const std::string &key) const;
        const CLIOptionConfig &getConfig(const std::string &key) const;

    private:
        std::vector<CLIOption> _options;
        std::unordered_map<std::string, CLIOptionConfig> _results;
        logger::Logger _logger;
    };

}

#endif //CLIMANAGER_HPP
