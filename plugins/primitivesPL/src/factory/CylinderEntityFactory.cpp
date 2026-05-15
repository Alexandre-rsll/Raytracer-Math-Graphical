/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** CylinderEntityFactory
*/

#include "factory/CylinderEntityFactory.hpp"
#include "entity/CylinderEntity.hpp"

namespace primitivesPL {
    std::unique_ptr<core::IEntity> CylinderEntityFactory::build(
        core::SceneParser &parser,
        const libconfig::Setting &config) const
    {
        try {
            const math::Vector3d center = core::SceneParser::buildVector3d(config, true, "center");
            const double radius = core::SceneParser::buildDouble(config, "radius");

            std::unique_ptr<core::IMaterial> ptr = parser.buildMaterial(config, "material");
            const math::MatrixTransformation trans = core::SceneParser::buildMatrixTransformation(config, "transformations");
            return std::make_unique<CylinderEntity>(center.toPoint(), radius, std::make_unique<core::MaterialAccesser>(std::move(ptr)), trans);

        } catch (const std::exception &e) {
            throw CylinderEntityFactoryException("Impossible to build cylinder at '" + config.getPath() + "'", e);
        }
    }
}
