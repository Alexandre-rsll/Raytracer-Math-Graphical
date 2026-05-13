/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** ConeEntityFactory
*/

#ifndef CONEENTITYFACTORY_HPP
    #define CONEENTITYFACTORY_HPP

    #include "core/IEntityFactory.hpp"
    #include "primitives/ConeEntity.hpp"

namespace primitivePL {

    class ConeEntityFactory : public core::IEntityFactory {
    public:
        std::unique_ptr<core::IEntity> build(const libconfig::Setting &config) override;
    };

}

#endif // CONEENTITYFACTORY_HPP
