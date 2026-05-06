/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** APluginLibrary
*/

#ifndef APLUGINLIBRARY_HPP
    #define APLUGINLIBRARY_HPP

    #include "ProgramException.hpp"
    #include "raytracer/IPlugin.hpp"

namespace raytracer {

    class PluginLibraryException : public ProgramException {
    public:
        explicit PluginLibraryException(const std::string &msg) : ProgramException(msg) {}
        explicit PluginLibraryException(const std::string &msg, const std::exception &reason) : ProgramException(msg, reason) {}
    };

    class APluginLibrary {
    public:
        APluginLibrary() : _instance(std::nullopt) {};

        virtual ~APluginLibrary() = default;

        void load(const std::string &path);
        void unload();

        [[nodiscard]] IPlugin &getInstance();

        APluginLibrary(const APluginLibrary &) = delete;
        APluginLibrary &operator=(const APluginLibrary &) = delete;
        APluginLibrary(APluginLibrary &&other) = delete;
        APluginLibrary &operator=(APluginLibrary &&other) = delete;

    protected:
        virtual void *_getSymbol(const std::string &symbol) = 0;
        virtual void _loadLibrary(const std::string &path) = 0;
        virtual void _unloadLibrary() = 0;

    private:
        std::optional<std::unique_ptr<IPlugin>> _instance;
    };
}

#endif //APLUGINLIBRARY_HPP