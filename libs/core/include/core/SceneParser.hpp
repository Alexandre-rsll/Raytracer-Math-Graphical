/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** SceneParser
*/

#ifndef RAYTRACER_SCENEPARSER_HPP
    #define RAYTRACER_SCENEPARSER_HPP

    #include <unordered_map>
    #include "core/Color.hpp"
    #include "core/ILight.hpp"
    #include "core/ISceneParserRegistries.hpp"
    #include "core/ProgramException.hpp"
    #include "core/Scene.hpp"
    #include "logger/Logger.hpp"
    #include "math/MatrixTransformation.hpp"

namespace core {

    class SceneParserException : public ProgramException {
    public:
        explicit SceneParserException(const std::string &msg) : ProgramException(msg) {}
        explicit SceneParserException(const std::string &msg, const std::exception &reason) : ProgramException(msg, reason) {}
    };

    class SceneParser {
    public:
        explicit SceneParser(const ISceneParserRegistries &registries) : _registries(registries) {};
        ~SceneParser() = default;

        [[nodiscard]] std::unique_ptr<Scene> buildScene(const std::string &config);
        [[nodiscard]] std::unique_ptr<Scene> buildScene(const libconfig::Setting &config);

        [[nodiscard]] std::unique_ptr<IEntity> buildEntity(const libconfig::Setting &config);
        [[nodiscard]] std::unique_ptr<ILight> buildLight(const libconfig::Setting &config);
        [[nodiscard]] std::unique_ptr<MaterialAccesser> buildMaterial(
            const libconfig::Setting &config,
            const std::string &key = ""
        );

        [[nodiscard]] std::unique_ptr<TextureAccesser> buildTexture(
            const libconfig::Setting &config,
            const std::string &key = ""
        );

        [[nodiscard]] static Camera buildCamera(const libconfig::Setting &config, const std::string &key = "");
        [[nodiscard]] static math::MatrixTransformation buildMatrixTransformation(const libconfig::Setting &config, const std::string &key = "");
        static void rectifyVector(math::Vector3d &vector);
        [[nodiscard]] static math::Vector3d buildVector3d(const libconfig::Setting &config, bool isComplete, const std::string &key = "");
        [[nodiscard]] static double buildDouble(const libconfig::Setting &config, const std::string &key = "", bool optional = false);
        [[nodiscard]] static const libconfig::Setting &getSetting(const libconfig::Setting &config, const std::string &key);
        [[nodiscard]] static Color buildColor(const libconfig::Setting &config, const std::string &key);

    private:
        void parseTextures(const libconfig::Setting &config, SceneBuilder &builder);
        void parseMaterials(const libconfig::Setting &config, SceneBuilder &builder);

        std::unordered_map<std::string, const IMaterial *> _materials;
        std::unordered_map<std::string, const ITexture *> _textures;
        const ISceneParserRegistries &_registries;
        logger::Logger _logger;
    };

}

#endif //RAYTRACER_SCENEPARSER_HPP
