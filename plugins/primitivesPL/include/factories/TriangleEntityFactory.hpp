/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** TriangleEntityFactory
*/

#ifndef TRIANGLEENTITYFACTORY_HPP
    #define TRIANGLEENTITYFACTORY_HPP

    #include "core/IEntityFactory.hpp"
    #include "primitives/TriangleEntity.hpp"

namespace primitivePL {

    class TriangleEntityFactory : public core::IEntityFactory {
    public:
        std::unique_ptr<core::IEntity> build(const libconfig::Setting &config) override;
    };

}

#endif // TRIANGLEENTITYFACTORY_HPP
