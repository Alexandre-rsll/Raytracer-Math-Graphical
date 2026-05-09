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

    class IEntityFactory {
    public:
        virtual ~IEntityFactory() = default;
        virtual std::unique_ptr<IEntity> build(const libconfig::Setting &config) = 0;
    };
}

#endif //IENTITYFACTORY_HPP