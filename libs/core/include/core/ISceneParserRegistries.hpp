/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** ISceneParserRegistries
*/

#ifndef RAYTRACER_ISCENEPARSERREGISTRIES_HPP
    #define RAYTRACER_ISCENEPARSERREGISTRIES_HPP

    #include "core/Registry.hpp"
    #include "core/IEntityFactory.hpp"

namespace core {

    using EntityFactoryRegistry = Registry<IEntityFactory>;

    class ISceneParserRegistries {
    public:
        virtual ~ISceneParserRegistries() = default;

        [[nodiscard]] virtual EntityFactoryRegistry &getEntityFactoryRegistry() noexcept = 0;
        [[nodiscard]] virtual const EntityFactoryRegistry &getEntityFactoryRegistry() const noexcept = 0;

    };
}

#endif //RAYTRACER_ISCENEPARSERREGISTRIES_HPP
