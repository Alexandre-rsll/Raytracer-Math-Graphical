/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** GlobalLightFactory
*/

#include "factory/GlobalLightFactory.hpp"

#include "core/SceneParser.hpp"
#include "lights/GlobalLight.hpp"

namespace lightsPL {
    [[nodiscard]] std::unique_ptr<core::ILight> GlobalLightFactory::build(core::SceneParser &parser, const libconfig::Setting &config) const
    {
        try {
            math::Vector3d direction = core::SceneParser::buildVector3d(config, true, "direction");
            core::Color color = core::SceneParser::buildColor(config, "color");

            return std::make_unique<GlobalLight>(direction, color);
        } catch (const std::exception &e) {
            throw GlobalLightFactoryException("Impossible to build GlobalLight", e);
        }
    }
}
