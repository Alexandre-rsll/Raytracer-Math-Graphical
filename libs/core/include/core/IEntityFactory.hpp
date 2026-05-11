/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** IEntityFactory
*/

#ifndef IENTITYFACTORY_HPP
    #define IENTITYFACTORY_HPP

    #include <libconfig.h++>
    #include <memory>

    #include "core/IEntity.hpp"

namespace core {

    class SceneParser;

    class IEntityFactory {
    public:
        virtual ~IEntityFactory() = default;
        [[nodiscard]] virtual std::unique_ptr<IEntity> build(SceneParser &parser, const libconfig::Setting &config) const = 0;
    };
}

#endif //IENTITYFACTORY_HPP