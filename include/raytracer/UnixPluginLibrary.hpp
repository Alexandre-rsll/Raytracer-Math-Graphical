/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** UnixPluginLibrary
*/

#ifndef UNIXPLUGINLIBRARY_HPP
    #define UNIXPLUGINLIBRARY_HPP

    #include "raytracer/APluginLibrary.hpp"

namespace raytracer {

    class UnixPluginLibraryException : public PluginLibraryException {
    public:
        explicit UnixPluginLibraryException(const char *msg) : PluginLibraryException(msg) {}
        explicit UnixPluginLibraryException(const char *msg, const std::exception &reason) : PluginLibraryException(msg, reason) {}
    };

    class UnixPluginLibrary : APluginLibrary {
    public:
        explicit UnixPluginLibrary() : _handler(nullptr) {}

        ~UnixPluginLibrary() override = default;

    protected:
        void _loadLibrary(const std::string &path) override;
        void _unloadLibrary() override;
        void *_getSymbol(const std::string &symbol) override;

    private:
        void *_handler;
    };

}

#endif //UNIXPLUGINLIBRARY_HPP
