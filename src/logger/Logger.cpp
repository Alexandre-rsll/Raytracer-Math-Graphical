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

        std::size_t lastScope = std::string::npos;
        int templateDepth = 0;

        for (std::size_t i = 0; i + 1 < end; ++i) {
            if (functionName[i] == '<')
                ++templateDepth;
            else if (functionName[i] == '>')
                --templateDepth;
            else if (
                templateDepth == 0 &&
                functionName[i] == ':' &&
                functionName[i + 1] == ':'
            ) {
                lastScope = i;
                ++i;
            }
        }

        if (lastScope == std::string::npos) {
            std::string result = functionName.substr(0, end);

            std::size_t pos = 0;
            while ((pos = result.find("::", pos)) != std::string::npos) {
                std::size_t start = pos;

                while (start > 0) {
                    const char c = result[start - 1];

                    if (!std::isalnum(static_cast<unsigned char>(c)) && c != '_')
                        break;

                    --start;
                }

                result.erase(start, pos + 2 - start);
                pos = start;
            }

            return result;
        }

        std::size_t previousScope = std::string::npos;
        templateDepth = 0;

        for (std::size_t i = 0; i + 1 < lastScope; ++i) {
            if (functionName[i] == '<')
                ++templateDepth;
            else if (functionName[i] == '>')
                --templateDepth;
            else if (
                templateDepth == 0 &&
                functionName[i] == ':' &&
                functionName[i + 1] == ':'
            ) {
                previousScope = i;
                ++i;
            }
        }

        const std::size_t start = previousScope == std::string::npos
            ? 0
            : previousScope + 2;

        std::string result = functionName.substr(start, lastScope - start);

        std::size_t pos = 0;
        while ((pos = result.find("::", pos)) != std::string::npos) {
            std::size_t nsStart = pos;

            while (nsStart > 0) {
                const char c = result[nsStart - 1];

                if (!std::isalnum(static_cast<unsigned char>(c)) && c != '_')
                    break;

                --nsStart;
            }

            result.erase(nsStart, pos + 2 - nsStart);
            pos = nsStart;
        }

        return result;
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
            _stream << " ["   << location.file_name() << ':' << location.line() << ']';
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
