/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** APluginLibrary
*/

#include "core/dlib/APluginLibrary.hpp"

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
            void *symbol = nullptr;

            try {
                symbol = _getSymbol("buildInstance");
            } catch (const std::exception &e) {
                throw PluginLibraryException("Impossible to load plugin", e);
            }

            if (symbol == nullptr) {
                throw PluginLibraryException(
                    "Plugin doesn't contain the 'buildInstance' entrypoint symbol"
                );
            }

            auto func = reinterpret_cast<IPlugin *(*)()>(symbol);

            IPlugin *plugin = func();
            if (plugin == nullptr) {
                throw PluginLibraryException(
                    "Plugin 'buildInstance' returned nullptr"
                );
            }

            _instance = std::unique_ptr<IPlugin>(plugin);
        }

        return *(_instance.value());
    }
}
