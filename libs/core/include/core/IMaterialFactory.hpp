/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** IMaterialFactory
*/

#ifndef IMATERIALFACTORY_HPP
    #define IMATERIALFACTORY_HPP

    #include <libconfig.h++>
    #include <memory>

    #include "core/IMaterial.hpp"

namespace core {

    class SceneParser;

    class IMaterialFactory {
    public:
        virtual ~IMaterialFactory() = default;
        [[nodiscard]] virtual std::unique_ptr<IMaterial> build(SceneParser &parser, const libconfig::Setting &config) const = 0;
    };
}

#endif //IMATERIALFACTORY_HPP