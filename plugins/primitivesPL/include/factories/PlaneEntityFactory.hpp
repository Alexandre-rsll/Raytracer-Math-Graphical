/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** PlaneEntityFactory
*/

#ifndef PLANEENTITYFACTORY_HPP
    #define PLANEENTITYFACTORY_HPP

    #include "core/IEntityFactory.hpp"
    #include "primitives/PlaneEntity.hpp"

namespace primitivePL {

    class PlaneEntityFactory : public core::IEntityFactory {
    public:
        std::unique_ptr<core::IEntity> build(const libconfig::Setting &config) override;
    };

}

#endif // PLANEENTITYFACTORY_HPP
