/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** TriangleEntityFactory
*/

#ifndef RAYTRACER_TRIANGLEENTITYFACTORY_HPP
    #define RAYTRACER_TRIANGLEENTITYFACTORY_HPP

#include <memory>

#include "core/IEntityFactory.hpp"
#include "core/SceneParser.hpp"

namespace primitivesPL {

    class TriangleEntityFactoryException : public ProgramException {
    public:
        explicit TriangleEntityFactoryException(const std::string &msg) : ProgramException(msg) {}
        explicit TriangleEntityFactoryException(const std::string &msg, const std::exception &reason) : ProgramException(msg, reason) {}
    };

    class TriangleEntityFactory : public core::IEntityFactory {
    public:
        explicit TriangleEntityFactory() = default;
        ~TriangleEntityFactory() override = default;

        std::unique_ptr<core::IEntity> build(core::SceneParser& parser, const libconfig::Setting& config) const override;
    };
}

#endif //RAYTRACER_TRIANGLEENTITYFACTORY_HPP
