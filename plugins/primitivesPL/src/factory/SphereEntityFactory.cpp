/*
** EPITECH PROJECT, 2026
** bsOpenCL
** File description:
** SphereEntity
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
            double radius = core::SceneParser::buildDouble(config, "radius");

            std::unique_ptr<core::IMaterial> ptr = parser.buildMaterial(config, "material");
            math::MatrixTransformation trans = core::SceneParser::buildMatrixTransformation(config, "transformations");
            return std::make_unique<SphereEntity>(pos.toPoint(), radius, std::make_unique<core::MaterialAccesser>(std::move(ptr)), trans);

        } catch (const std::exception &e) {
            throw SphereEntityFactoryException("Impossible to build sphere at '" + config.getPath() + "'", e);
        }
    }
}
