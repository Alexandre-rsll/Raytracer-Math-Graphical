/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** FlatColorMaterialFactory
*/

#ifndef RAYTRACER_FLATCOLORMATERIALFACTORY_HPP
    #define RAYTRACER_FLATCOLORMATERIALFACTORY_HPP

    #include "core/IMaterialFactory.hpp"
    #include "core/ProgramException.hpp"

namespace materialsPL {

    class FlatColorMaterialFactoryException : public ProgramException {
    public:
        explicit FlatColorMaterialFactoryException(const std::string &msg) : ProgramException(msg) {}
        explicit FlatColorMaterialFactoryException(const std::string &msg, const std::exception &reason) : ProgramException(msg, reason) {}
    };

    class FlatColorMaterialFactory : public core::IMaterialFactory {
    public:
        explicit FlatColorMaterialFactory() = default;
        ~FlatColorMaterialFactory() override = default;

        std::unique_ptr<core::IMaterial> build(core::SceneParser &parser, const libconfig::Setting &config) const override;
    };

}

#endif //RAYTRACER_FLATCOLORMATERIALFACTORY_HPP
