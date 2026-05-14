/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** PlaneEntityFactory
*/

#ifndef RAYTRACER_PLANEENTITYFACTORY_HPP
    #define RAYTRACER_PLANEENTITYFACTORY_HPP

    #include <memory>

    #include "core/IEntityFactory.hpp"
    #include "core/SceneParser.hpp"

namespace primitivesPL {

    class PlaneEntityFactoryException : public ProgramException {
    public:
        explicit PlaneEntityFactoryException(const std::string &msg) : ProgramException(msg) {}
        explicit PlaneEntityFactoryException(const std::string &msg, const std::exception &reason) : ProgramException(msg, reason) {}
    };

    class PlaneEntityFactory : public core::IEntityFactory {
    public:
        explicit PlaneEntityFactory() = default;
        ~PlaneEntityFactory() override = default;

        std::unique_ptr<core::IEntity> build(core::SceneParser& parser, const libconfig::Setting& config) const override;
    };
}

#endif //RAYTRACER_PLANEENTITYFACTORY_HPP
