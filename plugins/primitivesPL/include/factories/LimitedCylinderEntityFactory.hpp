/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** LimitedCylinderEntityFactory
*/

#ifndef LIMITEDCYLINDERENTITYFACTORY_HPP
    #define LIMITEDCYLINDERENTITYFACTORY_HPP

    #include "core/IEntityFactory.hpp"
    #include "primitives/LimitedCylinderEntity.hpp"

namespace primitivePL {

    class LimitedCylinderEntityFactory : public core::IEntityFactory {
    public:
        std::unique_ptr<core::IEntity> build(const libconfig::Setting &config) override;
    };

}

#endif // LIMITEDCYLINDERENTITYFACTORY_HPP
