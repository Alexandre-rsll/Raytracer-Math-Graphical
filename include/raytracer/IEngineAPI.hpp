/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** IEngineAPI
*/

#ifndef IENGINEAPI_HPP
    #define IENGINEAPI_HPP

    #include "cli/CLIManager.hpp"
    #include "raytracer/Registries.hpp"


namespace raytracer {

    class IEngineAPI {
    public:
        virtual ~IEngineAPI() = default;

        [[nodiscard]] virtual cli::CLIManager &getCLIManager() = 0;
        [[nodiscard]] virtual Registries &getRegistries() = 0;
    };

}

#endif //IENGINEAPI_HPP