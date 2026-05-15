/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** PlaneEntityFactory
*/

#include "factory/PlaneEntityFactory.hpp"
#include "entity/PlaneEntity.hpp"

namespace primitivesPL {
    std::unique_ptr<core::IEntity> PlaneEntityFactory::build(
        core::SceneParser &parser,
        const libconfig::Setting &config) const
    {
        try {
            const math::Vector3d normal = core::SceneParser::buildVector3d(config, true, "normal");
            const math::Vector3d point = core::SceneParser::buildVector3d(config, true, "point");

            std::unique_ptr<core::IMaterial> ptr = parser.buildMaterial(config, "material");
            const math::MatrixTransformation trans = core::SceneParser::buildMatrixTransformation(config, "transformations");
            const math::Vector3d worldNormal = math::Vector3dUtil::normalized(
                trans.inverse().transposed().transformVector(normal));
            const math::Point3d worldPoint = trans.transformPoint(point.toPoint());
            return std::make_unique<PlaneEntity>(worldNormal, worldPoint, std::make_unique<core::MaterialAccesser>(std::move(ptr)), trans);

        } catch (const std::exception &e) {
            throw PlaneEntityFactoryException("Impossible to build plane at '" + config.getPath() + "'", e);
        }
    }
}
