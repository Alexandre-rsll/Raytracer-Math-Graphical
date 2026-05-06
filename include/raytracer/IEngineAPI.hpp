/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** IEngineAPI
*/

#ifndef IENGINEAPI_HPP
    #define IENGINEAPI_HPP

    #include "cli/CLIManager.hpp"
    #include "raytracer/Canva.hpp"
    #include "raytracer/Registries.hpp"

namespace raytracer {

    class IEngineAPI {
    public:
        virtual ~IEngineAPI() = default;

        [[nodiscard]] virtual const cli::CLIManager &getCLIManager() const = 0;
        [[nodiscard]] virtual Registries &getRegistries() = 0;

        [[nodiscard]] virtual const Canva &getCanva() const = 0;
        [[nodiscard]] virtual Canva &getCanva() = 0;
    };

}

#endif //IENGINEAPI_HPP