/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** TransparantMaterialFactory
*/

#ifndef TRANSPARENTMATERIALFACTORY_HPP
    #define TRANSPARENTMATERIALFACTORY_HPP

    #include "core/IMaterialFactory.hpp"
    #include "core/ProgramException.hpp"

namespace materialsPL {

    class TransparentMaterialFactoryException : public ProgramException {
    public:
        explicit TransparentMaterialFactoryException(const std::string &msg) : ProgramException(msg) {}
        explicit TransparentMaterialFactoryException(const std::string &msg, const std::exception &reason) : ProgramException(msg, reason) {}
    };

    class TransparentMaterialFactory : public core::IMaterialFactory {
    public:
        explicit TransparentMaterialFactory() = default;
        ~TransparentMaterialFactory() override = default;

        std::unique_ptr<core::IMaterial> build(core::SceneParser &parser, const libconfig::Setting &config) const override;
    };

}

#endif //TRANSPARENTMATERIALFACTORY_HPP