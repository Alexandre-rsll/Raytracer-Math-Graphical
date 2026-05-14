/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** ConeEntityFactory
*/

#ifndef CONEENTITYFACTORY_HPP
    #define CONEENTITYFACTORY_HPP

    #include <memory>

    #include "core/IEntityFactory.hpp"
    #include "core/SceneParser.hpp"

namespace primitivesPL {

    class ConeEntityFactoryException : public ProgramException {
    public:
        explicit ConeEntityFactoryException(const std::string &msg) : ProgramException(msg) {}
        explicit ConeEntityFactoryException(const std::string &msg, const std::exception &reason) : ProgramException(msg, reason) {}
    };

    class ConeEntityFactory : public core::IEntityFactory {
    public:
        explicit ConeEntityFactory() = default;
        ~ConeEntityFactory() override = default;

        std::unique_ptr<core::IEntity> build(core::SceneParser& parser, const libconfig::Setting& config) const override;
    };
}

#endif // CONEENTITYFACTORY_HPP
