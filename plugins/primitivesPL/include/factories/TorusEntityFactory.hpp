/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** TorusEntityFactory
*/

#ifndef TORUSENTITYFACTORY_HPP
    #define TORUSENTITYFACTORY_HPP

    #include "core/IEntityFactory.hpp"
    #include "primitives/TorusEntity.hpp"

namespace primitivePL {

    class TorusEntityFactory : public core::IEntityFactory {
    public:
        std::unique_ptr<core::IEntity> build(const libconfig::Setting &config) override;
    };

}

#endif // TORUSENTITYFACTORY_HPP
