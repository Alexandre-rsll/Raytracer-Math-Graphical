/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** Logger
*/

#include "logger/Logger.hpp"

namespace logger {
    std::string Logger::_extractContext(const std::string &functionName)
    {
        const std::size_t parenthesis = functionName.find('(');
        const std::size_t end = parenthesis == std::string::npos
            ? functionName.size()
            : parenthesis;

        const std::size_t lastScope = functionName.rfind("::", end);

        if (lastScope == std::string::npos)
            return functionName.substr(0, end);

        const std::size_t previousScope = functionName.rfind("::", lastScope - 1);

        if (previousScope != std::string::npos)
            return functionName.substr(
                previousScope + 2,
                lastScope - previousScope - 2
            );

        const std::size_t space = functionName.rfind(' ', lastScope);
        const std::size_t start = space == std::string::npos ? 0 : space + 1;

        return functionName.substr(start, lastScope - start);
    }

    void Logger::_writePrefix(const Level &level, const std::source_location &location) const
    {
        if (level.getColor()) {
            const auto &c = *level.getColor();
            _stream << "\033[38;2;"
                    << static_cast<int>(c.r) << ';'
                    << static_cast<int>(c.g) << ';'
                    << static_cast<int>(c.b)
                    << "m";
        }

        _stream << '[' << level.getName() << ']';
        if (level.getColor())
            _stream << "\033[0m";
        #ifdef DBG
            _stream << " ["   << location.file_name() << ':' << location.line() << "] ";
        #endif //DBG
        _stream << " [" << _context << "] : ";
    }

    void Logger::setLevel(const LevelPower level)
    {
        _minPower = level;
    }

    std::ostream &Logger::error(const std::source_location &location)
    {
        return log(ERROR, location);
    }

    std::ostream &Logger::warn(const std::source_location &location)
    {
        return log(WARN, location);
    }

    std::ostream &Logger::info(const std::source_location &location)
    {
        return log(INFO, location);
    }

    std::ostream &Logger::debug(const std::source_location &location)
    {
        return log(DEBUG, location);
    }

    std::ostream &Logger::log(const Level &level, const std::source_location &location)
    {
        if (level.getLevelPower() < _minPower)
            return _nullStream;

        _writePrefix(level, location);
        return _stream;
    }


}
