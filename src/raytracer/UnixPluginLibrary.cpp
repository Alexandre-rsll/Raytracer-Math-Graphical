/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** UnixPluginLibrary
*/

#include <dlfcn.h>

#include "raytracer/UnixPluginLibrary.hpp"

#include <iostream>

namespace raytracer {
    void UnixPluginLibrary::_loadLibrary(const std::string &path)
    {
        if (_handler) {
            throw UnixPluginLibraryException("Library already loaded");
        }
        this->_handler = dlopen(path.c_str(), RTLD_LAZY);
        if (!this->_handler) {
            throw UnixPluginLibraryException(dlerror());
        }
    }

    void UnixPluginLibrary::_unloadLibrary()
    {
        if (!_handler) {
            return;
        }
        if (dlclose(this->_handler)) {
            throw UnixPluginLibraryException(dlerror());
        }
    }

    void *UnixPluginLibrary::_getSymbol(const std::string &symbol)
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
}
