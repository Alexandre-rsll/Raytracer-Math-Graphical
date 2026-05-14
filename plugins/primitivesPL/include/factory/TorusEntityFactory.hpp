/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** TorusEntityFactory
*/

#ifndef RAYTRACER_TORUSENTITYFACTORY_HPP
    #define RAYTRACER_TORUSENTITYFACTORY_HPP

    #include <memory>

    #include "core/IEntityFactory.hpp"
    #include "core/SceneParser.hpp"

namespace primitivesPL {

    class TorusEntityFactoryException : public ProgramException {
    public:
        explicit TorusEntityFactoryException(const std::string &msg) : ProgramException(msg) {}
        explicit TorusEntityFactoryException(const std::string &msg, const std::exception &reason) : ProgramException(msg, reason) {}
    };

    class TorusEntityFactory : public core::IEntityFactory {
    public:
        explicit TorusEntityFactory() = default;
        ~TorusEntityFactory() override = default;

        std::unique_ptr<core::IEntity> build(core::SceneParser& parser, const libconfig::Setting& config) const override;
    };
}

#endif //RAYTRACER_TORUSENTITYFACTORY_HPP
