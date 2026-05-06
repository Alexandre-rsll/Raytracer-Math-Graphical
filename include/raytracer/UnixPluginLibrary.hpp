/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** UnixPluginLibrary
*/

#ifndef UNIXPLUGINLIBRARY_HPP
    #define UNIXPLUGINLIBRARY_HPP

    #include <dlfcn.h>

    #include "raytracer/APluginLibrary.hpp"

namespace raytracer {

    class UnixPluginLibraryException : public PluginLibraryException {
    public:
        explicit UnixPluginLibraryException(const std::string &msg) : PluginLibraryException(msg) {}
        explicit UnixPluginLibraryException(const std::string &msg, const std::exception &reason) : PluginLibraryException(msg, reason) {}
    };

    class UnixPluginLibrary : APluginLibrary {
    public:
        explicit UnixPluginLibrary() : _handler(nullptr) {}

        ~UnixPluginLibrary() override = default;

    protected:
        void _loadLibrary(const std::string &path) override
        {
            if (_handler) {
                throw UnixPluginLibraryException("Library already loaded");
            }
            this->_handler = dlopen(path.c_str(), RTLD_LAZY);
            if (!this->_handler) {
                throw UnixPluginLibraryException(dlerror());
            }
        }

        void _unloadLibrary() override
        {
            if (!_handler) {
                return;
            }
            if (dlclose(this->_handler)) {
                throw UnixPluginLibraryException(dlerror());
            }
        }

        void *_getSymbol(const std::string &symbol) override
        {
            if (!_handler) {
                throw UnixPluginLibraryException("Library is not loaded");
            }
            void *sym = dlsym(_handler, symbol.c_str());
            if (!sym) {
                throw UnixPluginLibraryException(dlerror());
            }
            return sym;
        }

    private:
        void *_handler;
    };

}

#endif //UNIXPLUGINLIBRARY_HPP
