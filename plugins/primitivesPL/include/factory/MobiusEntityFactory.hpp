/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** MobiusEntityFactory
*/

#ifndef RAYTRACER_MOBIUSENTITYFACTORY_HPP
    #define RAYTRACER_MOBIUSENTITYFACTORY_HPP

    #include <memory>

    #include "core/IEntityFactory.hpp"
    #include "core/SceneParser.hpp"

namespace primitivesPL {

    class MobiusEntityFactoryException : public ProgramException {
    public:
        explicit MobiusEntityFactoryException(const std::string &msg) : ProgramException(msg) {}
        explicit MobiusEntityFactoryException(const std::string &msg, const std::exception &reason) : ProgramException(msg, reason) {}
    };

    class MobiusEntityFactory : public core::IEntityFactory {
    public:
        explicit MobiusEntityFactory() = default;
        ~MobiusEntityFactory() override = default;

        std::unique_ptr<core::IEntity> build(core::SceneParser &parser, const libconfig::Setting &config) const override;
    };

}

#endif //RAYTRACER_MOBIUSENTITYFACTORY_HPP
