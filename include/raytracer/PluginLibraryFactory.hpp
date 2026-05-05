/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** PluginLibraryFactory
*/

#ifndef PLUGINLIBRARYFACTORY_HPP
    #define PLUGINLIBRARYFACTORY_HPP

    #include <memory>

    #include "raytracer/APluginLibrary.hpp"

    #if defined(__unix__)
        #include "raytracer/UnixPluginLibrary.hpp"
        static const inline std::string LIB_EXTENSION = "so";
    #elif defined(__APPLE__)
        static const inline std::string LIB_EXTENSION = "dylib";
    #elif defined(_WIN32)
        static const inline std::string LIB_EXTENSION = "dll";
    #endif

namespace raytracer {

    class PluginLibraryFactoryException : public ProgramException {
    public:
        explicit PluginLibraryFactoryException(const char *msg) : ProgramException(msg) {}
        explicit PluginLibraryFactoryException(const char *msg, const std::exception &reason) : ProgramException(msg, reason) {}
    };

    class PluginLibraryFactory {
    public:
        PluginLibraryFactory() = delete;
        ~PluginLibraryFactory() = default;

        static std::unique_ptr<APluginLibrary> buildForDistrib()
        {
            #if defined(__unix__)
                return std::unique_ptr<APluginLibrary>(reinterpret_cast<APluginLibrary *>(new UnixPluginLibrary()));
            #elif defined(__APPLE__)
                throw PluginLibraryFactoryException("MacOS not implemented yet !");
            #elif defined(_WIN32)
                throw PluginLibraryFactoryException("Windows OS not implemented yet !");
            #else
                throw PluginLibraryFactoryException("Unknown OS distribution");
            #endif
        }
    };

}

#endif //PLUGINLIBRARYFACTORY_HPP