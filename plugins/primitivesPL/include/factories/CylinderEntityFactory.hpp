/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** CylinderEntityFactory
*/

#ifndef CYLINDERENTITYFACTORY_HPP
    #define CYLINDERENTITYFACTORY_HPP

    #include "core/IEntityFactory.hpp"
    #include "primitives/CylinderEntity.hpp"

namespace primitivePL {

    class CylinderEntityFactory : public core::IEntityFactory {
    public:
        std::unique_ptr<core::IEntity> build(const libconfig::Setting &config) override;
    };

}

#endif // CYLINDERENTITYFACTORY_HPP
