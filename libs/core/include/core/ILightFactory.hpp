/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** ILightFactory
*/

#ifndef ILIGHTFACTORY_HPP
    #define ILIGHTFACTORY_HPP

    #include <libconfig.h++>
    #include <memory>

    #include "core/ILight.hpp"

namespace core {

    class SceneParser;

    class ILightFactory {
    public:
        virtual ~ILightFactory() = default;
        [[nodiscard]] virtual std::unique_ptr<ILight> build(SceneParser &parser, const libconfig::Setting &config) const = 0;
    };
}

#endif //ILIGHTFACTORY_HPP