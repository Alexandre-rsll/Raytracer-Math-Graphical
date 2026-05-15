/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** SceneParser
*/

#include "core/SceneParser.hpp"

namespace core {
    [[nodiscard]] std::unique_ptr<Scene> SceneParser::buildScene(const std::string &config)
    {
        libconfig::Config cfg;

        cfg.readFile(config.c_str());
        return buildScene(cfg.getRoot());
    }

    [[nodiscard]] std::unique_ptr<IEntity> SceneParser::buildEntity(const libconfig::Setting &config)
    {
        if (!config.exists("name")) {
            throw SceneParserException("Invalid entity without 'name' key");
        }
        const std::string &name = config.lookup("name");

        if (!_registries.getEntityFactoryRegistry().haveInRegistry(name)) {
            throw SceneParserException("Entity \"" + name + "\" does not exist");
        }

        try {
            auto a = _registries.getEntityFactoryRegistry().get(name).build(*this, config);
            return std::move(a);
        } catch (const std::exception &e) {
            throw SceneParserException("Entity Parsing of \"" + name + "\" failed", e);
        }
    }

    std::unique_ptr<TextureAccesser> SceneParser::buildTexture(
        const libconfig::Setting &config,
        const std::string &key)
    {
        try {
            const auto &conf = key.empty() ? config : getSetting(config, key);

            if (conf.getType() == libconfig::Setting::TypeString) {
                const std::string name = conf;

                auto it = _textures.find(name);
                if (it == _textures.end())
                    throw SceneParserException("Texture reference \"" + name + "\" does not exist");

                return std::make_unique<TextureAccesser>(it->second);
            }

            if (!conf.exists("name"))
                throw SceneParserException("Invalid Texture without 'name' key");

            const std::string &name = conf.lookup("name");

            if (!_registries.getTextureFactoryRegistry().haveInRegistry(name))
                throw SceneParserException("Texture \"" + name + "\" does not exist");

            auto texture = _registries
                .getTextureFactoryRegistry()
                .get(name)
                .build(*this, conf);

            return std::make_unique<TextureAccesser>(std::move(texture));
        } catch (const std::exception &e) {
            throw SceneParserException(
                "Impossible to parse Texture at '" +
                config.getPath() +
                (key.empty() ? "" : "." + key) +
                "'",
                e
            );
        }
    }

    [[nodiscard]] std::unique_ptr<Scene> SceneParser::buildScene(const libconfig::Setting &config)
    {
        auto builder = SceneBuilder();

        builder.setCamera(buildCamera(config, "camera"));
        builder.setAmbient(buildColor(config, "ambient"));
        builder.setBgColor(buildColor(config, "bg_color"));

        parseTextures(config, builder);
        parseMaterials(config, builder);

        if (!config.exists("entities")) {
            throw SceneParserException("No entities found");
        }

        const libconfig::Setting &entities = config.lookup("entities");

        if (!entities.isList()) {
            throw SceneParserException("'entities' is not a list");
        }

        for (libconfig::SettingConstIterator it(entities); it != entities.end(); ++it) {
            try {
                builder.addEntity(buildEntity(*it));
            } catch (const std::exception &e) {
                _logger.warning() << e.what() << " (skipped)" << std::endl;
            }
        }

        if (!config.exists("lights")) {
            throw SceneParserException("No lights found");
        }

        const libconfig::Setting &lights = config.lookup("lights");

        if (!lights.isList()) {
            throw SceneParserException("'lights' is not a list");
        }

        for (libconfig::SettingConstIterator it(lights); it != lights.end(); ++it) {
            try {
                builder.addLight(buildLight(*it));
            } catch (const std::exception &e) {
                _logger.warning() << e.what() << " (skipped)" << std::endl;
            }
        }

        return builder.buildUnique();
    }

    void SceneParser::parseTextures(const libconfig::Setting &config, SceneBuilder &builder)
    {
        if (!config.exists("textures"))
            return;

        const libconfig::Setting &textures = config.lookup("textures");

        if (!textures.isGroup())
            throw SceneParserException("'textures' must be a group");

        for (int i = 0; i < textures.getLength(); ++i) {
            const libconfig::Setting &textureConf = textures[i];
            const std::string key = textureConf.getName();

            auto accesser = buildTexture(textureConf);
            const ITexture *ptr = accesser->ptr();

            if (!ptr)
                throw SceneParserException("Texture '" + key + "' is null");

            builder.addTexture(std::move(accesser));
            _textures[key] = ptr;
        }
    }

    void SceneParser::parseMaterials(const libconfig::Setting &config, SceneBuilder &builder)
    {
        if (!config.exists("materials"))
            return;

        const libconfig::Setting &materials = config.lookup("materials");

        if (!materials.isGroup())
            throw SceneParserException("'materials' must be a group");

        for (int i = 0; i < materials.getLength(); ++i) {
            const libconfig::Setting &materialConf = materials[i];
            const std::string key = materialConf.getName();

            auto accesser = buildMaterial(materialConf);
            const IMaterial *ptr = accesser->ptr();

            if (!ptr)
                throw SceneParserException("Material '" + key + "' is null");

            builder.addMaterial(std::move(accesser));
            _materials[key] = ptr;
        }
    }

    [[nodiscard]] std::unique_ptr<ILight> SceneParser::buildLight(const libconfig::Setting &config)
    {
        if (!config.exists("name")) {
            throw SceneParserException("Invalid entity without 'name' key");
        }
        const std::string &name = config.lookup("name");


        try {
            if (!_registries.getLightFactory().haveInRegistry(name)) {
                throw SceneParserException("Entity \"" + name + "\" does not exist");
            }
            return _registries.getLightFactory().get(name).build(*this, config);
        } catch (const std::exception &e) {
            throw SceneParserException("Impossible to parse Light at '" + config.getPath() +"'", e);
        }
    }

    std::unique_ptr<MaterialAccesser> SceneParser::buildMaterial(
        const libconfig::Setting &config,
        const std::string &key)
    {
        try {
            const auto &conf = key.empty() ? config : getSetting(config, key);

            if (conf.getType() == libconfig::Setting::TypeString) {
                const std::string name = conf;

                auto it = _materials.find(name);
                if (it == _materials.end())
                    throw SceneParserException("Material reference \"" + name + "\" does not exist");

                return std::make_unique<MaterialAccesser>(it->second);
            }

            if (!conf.exists("name"))
                throw SceneParserException("Invalid Material without 'name' key");

            const std::string &name = conf.lookup("name");

            if (!_registries.getMaterialFactoryRegistry().haveInRegistry(name))
                throw SceneParserException("Material \"" + name + "\" does not exist");

            auto material = _registries
                .getMaterialFactoryRegistry()
                .get(name)
                .build(*this, conf);

            return std::make_unique<MaterialAccesser>(std::move(material));
        } catch (const std::exception &e) {
            throw SceneParserException(
                "Impossible to parse Material at '" +
                config.getPath() +
                (key.empty() ? "" : "." + key) +
                "'",
                e
            );
        }
    }

    [[nodiscard]] const libconfig::Setting &SceneParser::getSetting(const libconfig::Setting &config, const std::string &key)
    {
        if (!config.exists(key)) {
            throw SceneParserException("key '" + config.getPath() + "." + key + "' does not exist");
        }
        return config.lookup(key);
    }

    [[nodiscard]] double SceneParser::buildDouble(const libconfig::Setting &config, const std::string &key, const bool optional)
    {
        try {
            auto &conf = key.empty() ? config : getSetting(config, key);

            if (!conf.isNumber()) {
                throw SceneParserException("key '" + conf.getPath() + "' is not a number)");
            }
            return conf;
        } catch (const std::exception &_) {
            if (optional) {
                return 0;
            }
            throw;
        }
    }

    [[nodiscard]] math::Vector3d SceneParser::buildVector3d(
        const libconfig::Setting &config,
        const bool isComplete,
        const std::string &key)
    {
        math::Vector3d v;

        auto &conf = key.empty() ? config : getSetting(config, key);

        try {
            v.setX(buildDouble(conf, "x", !isComplete));
            v.setY(buildDouble(conf, "y", !isComplete));
            v.setZ(buildDouble(conf, "z", !isComplete));
        } catch (const std::exception &e) {
            throw SceneParserException("Impossible to create Vector at '" + conf.getPath() + "'", e);
        }
        return v;
    }

    void SceneParser::rectifyVector(math::Vector3d &vector)
    {
        if (vector.getX() == 0)
            vector.setX(1);
        if (vector.getY() == 0)
            vector.setY(1);
        if (vector.getZ() == 0)
            vector.setZ(1);
    }

    [[nodiscard]] math::MatrixTransformation SceneParser::buildMatrixTransformation(const libconfig::Setting &config, const std::string &key)
    {
        math::MatrixTransformation transformation;

        if (!config.exists(key))
            return transformation;
        auto &conf = key.empty() ? config : getSetting(config, key);

        try {
            math::MatrixTransformation matrixT;
            if (conf.exists("translation")) {
                const math::Vector3d translation = buildVector3d(conf, true, "translation");
                matrixT = math::MatrixTransformation::translation(translation);
            }
            math::MatrixTransformation matrixR;
            if (conf.exists("rotation")) {
                const math::Vector3d rotation = buildVector3d(conf, true, "rotation");
                matrixR = math::MatrixTransformation::rotationX(rotation.getX());
                matrixR = matrixR * math::MatrixTransformation::rotationY(rotation.getY());
                matrixR = matrixR * math::MatrixTransformation::rotationZ(rotation.getZ());
            }
            math::MatrixTransformation matrixScale;
            if (conf.exists("scale")) {
                math::Vector3d scale = buildVector3d(conf, true, "scale");
                rectifyVector(scale);
                matrixScale = math::MatrixTransformation::scale(scale);
            }
            math::MatrixTransformation matrixShear;
            if (conf.exists("shear")) {
                auto &shear = getSetting(config, "shear");
                const math::Vector3d vx = buildVector3d(shear, true, "vx");
                const math::Vector3d vy = buildVector3d(shear, true, "vy");
                const math::Vector3d vz = buildVector3d(shear, true, "vz");
                matrixShear = math::MatrixTransformation::shear(vx, vy, vz);
            }
            transformation = matrixT * matrixR * matrixScale * matrixShear;
        } catch (const std::exception &e) {
            throw SceneParserException("Impossible to create Matrix Transformation at '" + conf.getPath() + "'", e);
        }
        return transformation;
    }

    [[nodiscard]] Camera SceneParser::buildCamera(const libconfig::Setting &config, const std::string &key)
    {
        try {
            const libconfig::Setting &conf = key.empty() ? config : getSetting(config, key);

            const math::Vector3d direction = buildVector3d(conf, true, "direction");
            const math::Point3d position = buildVector3d(conf, true, "position").toPoint();
            const double rollDegrees = buildDouble(conf, "roll", true);

            double fovDegrees = buildDouble(conf, "fov", true);
            if (fovDegrees < 0.0) {
                fovDegrees = 90;
            }

            math::Vector3d aspectVec = buildVector3d(conf, false, "aspect");

            if (aspectVec.getX() <= 0) {
                aspectVec.setX(16);
            }
            if (aspectVec.getY() <= 0) {
                aspectVec.setY(9);
            }
            const double aspectRatio = aspectVec.getX() / aspectVec.getY();

            return Camera(direction, position, rollDegrees, fovDegrees, aspectRatio);

        } catch (const std::exception &e) {
            const std::string path = config.getPath() + (key.empty() ? "" : "." + key);
            throw SceneParserException("Impossible to build Camera at '" + path + "'", e);
        }
    }

    [[nodiscard]] Color SceneParser::buildColor(const libconfig::Setting &config, const std::string &key)
    {
        Color c;

        auto &conf = key.empty() ? config : getSetting(config, key);

        try {
            c.setR(buildDouble(conf, "r", false));
            c.setG(buildDouble(conf, "g", false));
            c.setB(buildDouble(conf, "b", false));
        } catch (const std::exception &e) {
            throw SceneParserException("Impossible to create Color at '" + conf.getPath() + "'", e);
        }
        return c;
    }
}
