/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** LimitedCylinderEntityFactory
*/

#ifndef RAYTRACER_LIMITEDCYLINDERENTITYFACTORY_HPP
    #define RAYTRACER_LIMITEDCYLINDERENTITYFACTORY_HPP

#include <memory>

#include "core/IEntityFactory.hpp"
#include "core/SceneParser.hpp"

namespace primitivesPL {

    class LimitedCylinderEntityFactoryException : public ProgramException {
    public:
        explicit LimitedCylinderEntityFactoryException(const std::string &msg) : ProgramException(msg) {}
        explicit LimitedCylinderEntityFactoryException(const std::string &msg, const std::exception &reason) : ProgramException(msg, reason) {}
    };

    class LimitedCylinderEntityFactory : public core::IEntityFactory {
    public:
        explicit LimitedCylinderEntityFactory() = default;
        ~LimitedCylinderEntityFactory() override = default;

        std::unique_ptr<core::IEntity> build(core::SceneParser& parser, const libconfig::Setting& config) const override;
    };
}

#endif //RAYTRACER_LIMITEDCYLINDERENTITYFACTORY_HPP
