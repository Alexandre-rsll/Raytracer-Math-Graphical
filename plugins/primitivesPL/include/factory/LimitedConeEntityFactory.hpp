/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** LimitedConeEntityFactory
*/

#ifndef RAYTRACER_LIMITEDCONEENTITYFACTORY_HPP
    #define RAYTRACER_LIMITEDCONEENTITYFACTORY_HPP

    #include <memory>

    #include "core/IEntityFactory.hpp"
    #include "core/SceneParser.hpp"

namespace primitivesPL {

    class LimitedConeEntityFactoryException : public ProgramException {
    public:
        explicit LimitedConeEntityFactoryException(const std::string &msg) : ProgramException(msg) {}
        explicit LimitedConeEntityFactoryException(const std::string &msg, const std::exception &reason) : ProgramException(msg, reason) {}
    };

    class LimitedConeEntityFactory : public core::IEntityFactory {
    public:
        explicit LimitedConeEntityFactory() = default;
        ~LimitedConeEntityFactory() override = default;

        std::unique_ptr<core::IEntity> build(core::SceneParser& parser, const libconfig::Setting& config) const override;
    };
}

#endif //RAYTRACER_LIMITEDCONEENTITYFACTORY_HPP
