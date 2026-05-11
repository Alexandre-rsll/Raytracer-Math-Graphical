/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** APluginLibrary
*/

#include "../../include/core/dlib/APluginLibrary.hpp"

namespace core {
    void APluginLibrary::load(const std::string &path)
    {
        if (_instance.has_value()) {
            unload();
        }
        _loadLibrary(path);
    }

    void APluginLibrary::unload()
    {
        _instance = std::nullopt;
        _unloadLibrary();
    }

    IPlugin &APluginLibrary::getInstance()
    {
        if (!_instance.has_value()) {
            void *symbol;
            try {
                symbol = _getSymbol("buildInstance");
            } catch (const std::exception &e) {
                throw PluginLibraryException("Impossible to load plugin", e);
            }

            if (symbol == nullptr) {
                throw PluginLibraryException("Plugin doesn't contains the 'buildInstance' entrypoint symbol");
            }
            const auto func = reinterpret_cast<IPlugin *(*)()>(symbol);
            if (func == nullptr) {
                throw PluginLibraryException("Plugin 'buildInstance' symbol cannot be casted to the correct function ptr");
            }
            this->_instance = std::unique_ptr<IPlugin>(func());
        }
        return *_instance.value();
    }
}
