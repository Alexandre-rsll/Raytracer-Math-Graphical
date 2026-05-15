/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** ISceneParserRegistries
*/

#ifndef RAYTRACER_ISCENEPARSERREGISTRIES_HPP
    #define RAYTRACER_ISCENEPARSERREGISTRIES_HPP

    #include "ITextureFactory.hpp"
    #include "core/Registry.hpp"
    #include "core/IEntityFactory.hpp"
    #include "core/ILightFactory.hpp"
    #include "core/IMaterialFactory.hpp"

namespace core {

    using EntityFactoryRegistry = Registry<IEntityFactory>;
    using LightFactoryRegistry = Registry<ILightFactory>;
    using MaterialFactoryRegistry = Registry<IMaterialFactory>;
    using TextureFactoryRegistry = Registry<ITextureFactory>;

    class ISceneParserRegistries {
    public:
        virtual ~ISceneParserRegistries() = default;

        [[nodiscard]] virtual EntityFactoryRegistry &getEntityFactoryRegistry() noexcept = 0;
        [[nodiscard]] virtual const EntityFactoryRegistry &getEntityFactoryRegistry() const noexcept = 0;

        [[nodiscard]] virtual const LightFactoryRegistry &getLightFactory() const noexcept = 0;
        [[nodiscard]] virtual LightFactoryRegistry &getLightFactory() noexcept = 0;

        [[nodiscard]] virtual const MaterialFactoryRegistry &getMaterialFactoryRegistry() const noexcept = 0;
        [[nodiscard]] virtual MaterialFactoryRegistry &getMaterialFactoryRegistry() noexcept = 0;

        [[nodiscard]] virtual const TextureFactoryRegistry &getTextureFactoryRegistry() const noexcept = 0;
        [[nodiscard]] virtual TextureFactoryRegistry &getTextureFactoryRegistry() noexcept = 0;

    };
}

#endif //RAYTRACER_ISCENEPARSERREGISTRIES_HPP
