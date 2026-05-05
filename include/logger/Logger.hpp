/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** Logger
*/

#ifndef LOGGER_HPP
    #define LOGGER_HPP

    #include <cstdint>
#include <iostream>
#include <optional>
    #include <ostream>
    #include <source_location>
    #include <streambuf>
    #include <string>
#include <utility>

namespace logger {

    using LevelPower = std::uint32_t;

    struct LogColor {
        explicit LogColor(
            const std::uint8_t r,
            const std::uint8_t g,
            const std::uint8_t b
        ) : r(r), g(g), b(b) {}

        std::uint8_t r;
        std::uint8_t g;
        std::uint8_t b;
    };

    class Level {
    public:
        explicit Level(std::string name, const LevelPower levelPower)
        : _name(std::move(name)), _levelPower(levelPower), _color(std::nullopt) {}

        explicit Level(
            std::string name,
            const LevelPower levelPower,
            const LogColor color
        ) : _name(std::move(name)), _levelPower(levelPower), _color(color) {}

        [[nodiscard]] const std::string &getName() const { return _name; }
        [[nodiscard]] LevelPower getLevelPower() const { return _levelPower; }
        [[nodiscard]] const std::optional<LogColor> &getColor() const { return _color; }

    private:
        std::string _name;
        LevelPower _levelPower;
        std::optional<LogColor> _color;
    };

    static const auto DEBUG = Level("DEBUG", 0, LogColor(50, 255, 80));
    static const auto INFO = Level("INFO", 10);
    static const auto WARN = Level("WARN", 20, LogColor(255, 165, 0));
    static const auto ERROR = Level("ERROR", 30, LogColor(255, 0, 0));

    #ifdef DBG
        static const Level &DEFAULT_LEVEL = DEBUG;
    #else
        static const Level &DEFAULT_LEVEL = INFO;
    #endif

    class NullBuffer : public std::streambuf {
    public:
        int overflow(const int c) override { return c; }
    };

    static std::ostream &classicOut = std::cout;

    class Logger {
    public:
        explicit Logger(
            std::ostream &stream,
            std::string context,
            const LevelPower minLevel = DEFAULT_LEVEL.getLevelPower()
        )
        : _minPower(minLevel),
          _stream(stream),
          _context(std::move(context)),
          _nullStream(&_nullBuffer) {}

        explicit Logger(
            std::ostream &stream = classicOut,
            const LevelPower minLevel = DEFAULT_LEVEL.getLevelPower(),
            const std::source_location location = std::source_location::current()
        )
        : _minPower(minLevel),
          _stream(stream),
          _context(_extractContext(location.function_name())),
          _nullStream(&_nullBuffer) {}

        std::ostream &log(const Level &level, const std::source_location &location = std::source_location::current());

        std::ostream &debug(const std::source_location &location = std::source_location::current());
        std::ostream &info(const std::source_location &location = std::source_location::current());
        std::ostream &warn(const std::source_location &location = std::source_location::current());
        std::ostream &error(const std::source_location &location = std::source_location::current());

        void setLevel(LevelPower level);

    private:
        static std::string _extractContext(const std::string &functionName);

        void _writePrefix(const Level &level, const std::source_location &location) const;

        LevelPower _minPower;
        std::ostream &_stream;
        std::string _context;

        NullBuffer _nullBuffer;
        std::ostream _nullStream;
    };

}

#endif // LOGGER_HPP
