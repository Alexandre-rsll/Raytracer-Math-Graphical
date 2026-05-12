/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** LimitedConeEntityFactory
*/

#ifndef LIMITEDCONEENTITYFACTORY_HPP
    #define LIMITEDCONEENTITYFACTORY_HPP

    #include "core/IEntityFactory.hpp"
    #include "primitives/LimitedConeEntity.hpp"

namespace primitivePL {

    class LimitedConeEntityFactory : public core::IEntityFactory {
    public:
        std::unique_ptr<core::IEntity> build(const libconfig::Setting &config) override;
    };

}

#endif // LIMITEDCONEENTITYFACTORY_HPP
