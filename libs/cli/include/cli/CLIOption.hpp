/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** CLIOption
*/

#ifndef CLIOPTION_HPP
    #define CLIOPTION_HPP

    #include <optional>
    #include <string>

namespace cli {

    struct CLIOption {
        explicit CLIOption() = default;
        ~CLIOption() = default;

        std::string key;
        std::string description = "No description";
        std::optional<std::string> reducedKey;
        bool hasValue = false;
        bool isOptional = false;
        std::optional<std::string> defaultValue;
    };


    class CLIOptionBuilder {
    public:
        explicit CLIOptionBuilder() = default;
        ~CLIOptionBuilder() = default;

        CLIOptionBuilder &setKey(const std::string &key)
        {
            _config.key = key;
            return *this;
        }

        CLIOptionBuilder &setReducedKey(const std::optional<std::string> &reducedKey)
        {
            _config.reducedKey = reducedKey;
            return *this;
        }

        CLIOptionBuilder &setHasValue(const bool hasValue)
        {
            _config.hasValue = hasValue;
            return *this;
        }

        CLIOptionBuilder &setIsOptional(const bool isOptional)
        {
            _config.isOptional = isOptional;
            return *this;
        }

        CLIOptionBuilder &setDefaultValue(const std::optional<std::string> &defaultValue)
        {
            _config.defaultValue = defaultValue;
            return *this;
        }

        CLIOptionBuilder &setDescription(const std::string &description)
        {
            _config.description = description;
            return *this;
        }

        [[nodiscard]]
        CLIOption build()
        {
            return _config;
        }

    private:
        CLIOption _config;
    };
}

#endif //CLIOPTION_HPP
