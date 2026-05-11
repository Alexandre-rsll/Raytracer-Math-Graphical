/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** IEngineAPI
*/

#ifndef IENGINEAPI_HPP
    #define IENGINEAPI_HPP

#include <future>

    #include "cli/CLIManager.hpp"
    #include "core/Canva.hpp"
    #include "core/Registries.hpp"
    #include "core/Scene.hpp"

namespace core {

    class IEngineAPI {
    public:
        virtual ~IEngineAPI() = default;

        [[nodiscard]] virtual const cli::CLIManager &getCLIManager() const = 0;
        [[nodiscard]] virtual Registries &getRegistries() = 0;

        [[nodiscard]] virtual const Canva &getCanva() const = 0;
        [[nodiscard]] virtual Canva &getCanva() = 0;

        [[nodiscard]] virtual const Scene &getScene() const = 0;

        virtual std::future<void> runOnMainThread(std::function<void()> fn) = 0;
    };

}

#endif //IENGINEAPI_HPP