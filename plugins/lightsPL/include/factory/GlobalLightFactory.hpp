/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** GlobalLightFactory
*/

#ifndef RAYTRACER_GLOBALLIGHTFACTORY_HPP
    #define RAYTRACER_GLOBALLIGHTFACTORY_HPP

    #include "core/ILightFactory.hpp"
    #include "core/ProgramException.hpp"

namespace lightsPL {

    class GlobalLightFactoryException : public ProgramException {
    public:
        explicit GlobalLightFactoryException(const std::string &msg) : ProgramException(msg) {}
        explicit GlobalLightFactoryException(const std::string &msg, const std::exception &reason) : ProgramException(msg, reason) {}
    };

    class GlobalLightFactory : public core::ILightFactory {
    public:
        explicit GlobalLightFactory() = default;
        ~GlobalLightFactory() override = default;

        [[nodiscard]] std::unique_ptr<core::ILight> build(core::SceneParser &parser, const libconfig::Setting &config) const override;
    };
}

#endif //RAYTRACER_GLOBALLIGHTFACTORY_HPP
