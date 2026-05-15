/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** LimitedCylinderEntityFactory
*/

#include "factory/LimitedCylinderEntityFactory.hpp"
#include "entity/LimitedCylinderEntity.hpp"

namespace primitivesPL {
    std::unique_ptr<core::IEntity> LimitedCylinderEntityFactory::build(
        core::SceneParser &parser,
        const libconfig::Setting &config) const
    {
        try {
            const math::Vector3d baseCenter = core::SceneParser::buildVector3d(config, true, "baseCenter");
            const double radius = core::SceneParser::buildDouble(config, "radius");
            const double height = core::SceneParser::buildDouble(config, "height");

            std::unique_ptr<core::IMaterial> ptr = parser.buildMaterial(config, "material");
            const math::MatrixTransformation trans = core::SceneParser::buildMatrixTransformation(config, "transformations");
            return std::make_unique<LimitedCylinderEntity>(baseCenter.toPoint(), radius, height, std::make_unique<core::MaterialAccesser>(std::move(ptr)), trans);

        } catch (const std::exception &e) {
            throw LimitedCylinderEntityFactoryException("Impossible to build limited cylinder at '" + config.getPath() + "'", e);
        }
    }
}
