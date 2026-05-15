/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** TorusEntityFactory
*/

#include "factory/TorusEntityFactory.hpp"
#include "entity/TorusEntity.hpp"

namespace primitivesPL {
    std::unique_ptr<core::IEntity> TorusEntityFactory::build(
        core::SceneParser &parser,
        const libconfig::Setting &config) const
    {
        try {
            const math::Vector3d center = core::SceneParser::buildVector3d(config, true, "center");
            const double majorR = core::SceneParser::buildDouble(config, "majorR");
            const double minorR = core::SceneParser::buildDouble(config, "minorR");

            std::unique_ptr<core::IMaterial> ptr = parser.buildMaterial(config, "material");
            const math::MatrixTransformation trans = core::SceneParser::buildMatrixTransformation(config, "transformations");
            return std::make_unique<TorusEntity>(center.toPoint(), majorR, minorR, std::make_unique<core::MaterialAccesser>(std::move(ptr)), trans);

        } catch (const std::exception &e) {
            throw TorusEntityFactoryException("Impossible to build torus at '" + config.getPath() + "'", e);
        }
    }
}
