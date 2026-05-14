/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** PointLightFactory.cpp
*/

#ifndef RAYTRACER_POINTLIGHTFACTORY_HPP
    #define RAYTRACER_POINTLIGHTFACTORY_HPP

    #include "core/ILightFactory.hpp"
    #include "core/ProgramException.hpp"

namespace lightsPL {

    class PointLightFactoryException : public ProgramException {
    public:
        explicit PointLightFactoryException(const std::string &msg) : ProgramException(msg) {}
        explicit PointLightFactoryException(const std::string &msg, const std::exception &reason) : ProgramException(msg, reason) {}
    };

    class PointLightFactory : public core::ILightFactory {
    public:
        explicit PointLightFactory() = default;
        ~PointLightFactory() override = default;

        [[nodiscard]] std::unique_ptr<core::ILight> build(core::SceneParser &parser, const libconfig::Setting &config) const override;
    };
}


#endif //RAYTRACER_POINTLIGHTFACTORY_HPP
