/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** MirrorMaterialFactory
*/


#ifndef RAYTRACER_MIRRORMATERIALFACTORY_HPP
    #define RAYTRACER_MIRRORMATERIALFACTORY_HPP

    #include "core/IMaterialFactory.hpp"
    #include "core/ProgramException.hpp"

namespace materialsPL {

    class MirrorMaterialFactoryException : public ProgramException {
    public:
        explicit MirrorMaterialFactoryException(const std::string &msg) : ProgramException(msg) {}
        explicit MirrorMaterialFactoryException(const std::string &msg, const std::exception &reason) : ProgramException(msg, reason) {}
    };

    class MirrorMaterialFactory : public core::IMaterialFactory {
    public:
        explicit MirrorMaterialFactory() = default;
        ~MirrorMaterialFactory() override = default;

        std::unique_ptr<core::IMaterial> build(core::SceneParser &parser, const libconfig::Setting &config) const override;
    };

}

#endif //RAYTRACER_MIRRORMATERIALFACTORY_HPP
