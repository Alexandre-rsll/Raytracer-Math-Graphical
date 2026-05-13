/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** SphereEntityFactory
*/

#ifndef SPHEREENTITYFACTORY_HPP
    #define SPHEREENTITYFACTORY_HPP

    #include "core/IEntityFactory.hpp"
    #include "primitives/SphereEntity.hpp"

namespace primitivePL {

    class SphereEntityFactory : public core::IEntityFactory {
    public:
        std::unique_ptr<core::IEntity> build(const libconfig::Setting &config) override;
    };

}

#endif // SPHEREENTITYFACTORY_HPP
