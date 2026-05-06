#ifndef WINDOWSPLUGINLIBRARY_HPP
    #define WINDOWSPLUGINLIBRARY_HPP

    #include <windows.h>
    #include <string>
    #include <exception>

    #include "APluginLibrary.hpp"
    #include "raytracer/APluginLibrary.hpp"

namespace raytracer {

    class WindowsPluginLibraryException : public PluginLibraryException {
    public:
        explicit WindowsPluginLibraryException(const std::string &msg)
            : PluginLibraryException(msg) {}

        explicit WindowsPluginLibraryException(const std::string &msg, const std::exception &reason)
            : PluginLibraryException(msg, reason) {}
    };

    class WindowsPluginLibrary : public APluginLibrary {
    public:
        explicit WindowsPluginLibrary() : _handler(nullptr) {}

        ~WindowsPluginLibrary() override = default;

    protected:
        void _loadLibrary(const std::string &path) override
        {
            if (_handler) {
                throw WindowsPluginLibraryException("Library already loaded");
            }

            this->_handler = LoadLibraryA(path.c_str());

            if (!this->_handler) {
                throw WindowsPluginLibraryException("Failed to load library");
            }
        }

        void _unloadLibrary() override
        {
            if (!_handler) {
                return;
            }

            if (!FreeLibrary(this->_handler)) {
                throw WindowsPluginLibraryException("Failed to unload library");
            }
            this->_handler = nullptr;
        }

        void *_getSymbol(const std::string &symbol) override
        {
            if (!_handler) {
                throw WindowsPluginLibraryException("Library is not loaded");
            }
            FARPROC sym = GetProcAddress(this->_handler, symbol.c_str());
            if (!sym) {
                throw WindowsPluginLibraryException("Failed to get symbol");
            }
            return reinterpret_cast<void *>(sym);
        }

    private:
        HMODULE _handler;
    };

}

#endif //WINDOWSPLUGINLIBRARY_HPP
