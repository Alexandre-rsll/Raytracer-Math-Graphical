/*
** EPITECH PROJECT, 2026
** bsOpenCL
** File description:
** SphereEntityFactory
*/

#include "factory/SphereEntityFactory.hpp"
#include "entity/SphereEntity.hpp"

namespace primitivesPL {
    std::unique_ptr<core::IEntity> SphereEntityFactory::build(
        core::SceneParser &parser,
        const libconfig::Setting &config) const
    {
        try {
            const math::Vector3d pos = core::SceneParser::buildVector3d(config, true, "position");
            const double radius = core::SceneParser::buildDouble(config, "radius");

            std::unique_ptr<core::IMaterial> ptr = parser.buildMaterial(config, "material");
            const math::MatrixTransformation trans = core::SceneParser::buildMatrixTransformation(config, "transformations");
            const math::Point3d worldPos = trans.transformPoint(pos.toPoint());
            return std::make_unique<SphereEntity>(worldPos, radius, std::make_unique<core::MaterialAccesser>(std::move(ptr)), trans);

        } catch (const std::exception &e) {
            throw SphereEntityFactoryException("Impossible to build sphere at '" + config.getPath() + "'", e);
        }
    }
}
