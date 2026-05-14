/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** PointLightFactory
*/

#include "factory/PointLightFactory.hpp"

#include "core/SceneParser.hpp"
#include "lights/PointLight.hpp"

namespace lightsPL {
    [[nodiscard]] std::unique_ptr<core::ILight> PointLightFactory::build(core::SceneParser &parser, const libconfig::Setting &config) const
    {
        try {
            const math::Vector3d position = core::SceneParser::buildVector3d(config, true, "position");
            core::Color color = core::SceneParser::buildColor(config, "color");
            double intensity = 1.0;

            if (config.exists("intensity")) {
                const libconfig::Setting &intensityConf = config.lookup("intensity");

                if (!intensityConf.isNumber()) {
                    throw core::SceneParserException("'" + intensityConf.getPath() + "' need to e a double");
                }
                intensity = intensityConf;
            }

            return std::make_unique<PointLight>(position.toPoint(), color, intensity);
        } catch (const std::exception &e) {
            throw PointLightFactoryException("Impossible to build PointLight", e);
        }
    }
}
