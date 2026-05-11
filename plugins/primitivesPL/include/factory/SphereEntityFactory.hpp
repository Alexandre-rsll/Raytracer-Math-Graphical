/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** SphereEntityFactory
*/

#ifndef RAYTRACER_SPHEREENTITYFACTORY_HPP
    #define RAYTRACER_SPHEREENTITYFACTORY_HPP

    #include "core/IEntityFactory.hpp"
    #include "core/SceneParser.hpp"

namespace primitivesPL {

    class SphereEntityFactoryException : public ProgramException {
    public:
        explicit SphereEntityFactoryException(const std::string &msg) : ProgramException(msg) {}
        explicit SphereEntityFactoryException(const std::string &msg, const std::exception &reason) : ProgramException(msg, reason) {}
    };

    class SphereEntityFactory : public core::IEntityFactory {
    public:
        explicit SphereEntityFactory() = default;
        ~SphereEntityFactory() override = default;

        std::unique_ptr<core::IEntity> build(core::SceneParser &parser, const libconfig::Setting &config) const override;
    };
}

#endif //RAYTRACER_SPHEREENTITYFACTORY_HPP
