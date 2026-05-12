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
    #include "core/ILightFactory.hpp"

namespace core {

    using EntityFactoryRegistry = Registry<IEntityFactory>;
    using LightFactoryRegistry = Registry<ILightFactory>;

    class ISceneParserRegistries {
    public:
        virtual ~ISceneParserRegistries() = default;

        [[nodiscard]] virtual EntityFactoryRegistry &getEntityFactoryRegistry() noexcept = 0;
        [[nodiscard]] virtual const EntityFactoryRegistry &getEntityFactoryRegistry() const noexcept = 0;

        [[nodiscard]] virtual const LightFactoryRegistry &getLightFactory() const noexcept = 0;
        [[nodiscard]] virtual LightFactoryRegistry &getLightFactory() noexcept = 0;

    };
}

#endif //RAYTRACER_ISCENEPARSERREGISTRIES_HPP
