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

namespace raytracer {

    template<typename T>
    class Registry {
    public:
        explicit Registry() = default;
        void addToRegistry(const std::string &name, std::unique_ptr<T> obj)
        {
            _registry[name] = obj;
        }

        const T &get(const std::string &name)
        {
            return _registry.at(name).get();
        }

    private:
        std::unordered_map<std::string, std::unique_ptr<T>> _registry;
    };
}

#endif //REGISTRY_HPP