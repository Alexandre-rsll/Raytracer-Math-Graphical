/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** GlassMaterialFactory
*/

#ifndef GLASSMATERIALFACTORY_HPP
    #define GLASSMATERIALFACTORY_HPP

    #include "core/IMaterialFactory.hpp"
    #include "core/ProgramException.hpp"

namespace materialsPL {

    class GlassMaterialFactoryException : public ProgramException {
    public:
        explicit GlassMaterialFactoryException(const std::string &msg)
            : ProgramException(msg) {}

        explicit GlassMaterialFactoryException(
            const std::string &msg,
            const std::exception &reason
        )
            : ProgramException(msg, reason) {}
    };

    class GlassMaterialFactory : public core::IMaterialFactory {
    public:
        GlassMaterialFactory() = default;
        ~GlassMaterialFactory() override = default;

        std::unique_ptr<core::IMaterial> build(
            core::SceneParser &parser,
            const libconfig::Setting &config
        ) const override;
    };

}

#endif // GLASSMATERIALFACTORY_HPP
