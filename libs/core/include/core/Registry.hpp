/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** Registry
*/

#ifndef REGISTRY_HPP
    #define REGISTRY_HPP

    #include <memory>
    #include <string>
    #include <unordered_map>

    #include "logger/Logger.hpp"

namespace core {

    template<typename T>
    class Registry {
    public:
        explicit Registry() : _logger(logger::classicOut)
        {
            _logger.debug() << "Registry created !" << std::endl;
        };

        ~Registry()
        {
            _logger.debug() << "Registry destroyed !" << std::endl;
        }

        void addToRegistry(const std::string &name, std::unique_ptr<T> obj)
        {
    _logger.info() << "Registering '" << name << "' ptr=" << obj.get() << std::endl;
            _registry[name] = std::move(obj);
        }

        const T &get(const std::string &name) const
        {
            return *_registry.at(name);
        }

        T &get(const std::string &name)
        {
            return *_registry.at(name);
        }

        bool haveInRegistry(const std::string &name) const
        {
            return _registry.contains(name);
        }

        void clear()
        {
            _registry.clear();
        }

    private:
        std::unordered_map<std::string, std::unique_ptr<T>> _registry;

        logger::Logger _logger;
    };
}

#endif //REGISTRY_HPP