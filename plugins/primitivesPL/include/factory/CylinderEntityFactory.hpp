/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** CylinderEntityFactory
*/

#ifndef RAYTRACER_CYLINDERENTITYFACTORY_HPP
    #define RAYTRACER_CYLINDERENTITYFACTORY_HPP

    #include <memory>

    #include "core/IEntityFactory.hpp"
    #include "core/SceneParser.hpp"

namespace primitivesPL {

    class CylinderEntityFactoryException : public ProgramException {
    public:
        explicit CylinderEntityFactoryException(const std::string &msg) : ProgramException(msg) {}
        explicit CylinderEntityFactoryException(const std::string &msg, const std::exception &reason) : ProgramException(msg, reason) {}
    };

    class CylinderEntityFactory : public core::IEntityFactory {
    public:
        explicit CylinderEntityFactory() = default;
        ~CylinderEntityFactory() override = default;

        std::unique_ptr<core::IEntity> build(core::SceneParser& parser, const libconfig::Setting& config) const override;
    };
}

#endif //RAYTRACER_CYLINDERENTITYFACTORY_HPP
