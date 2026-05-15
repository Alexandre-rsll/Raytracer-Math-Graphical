/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** LimitedConeEntityFactory
*/

#include "factory/LimitedConeEntityFactory.hpp"
#include "entity/LimitedConeEntity.hpp"

namespace primitivesPL {
    std::unique_ptr<core::IEntity> LimitedConeEntityFactory::build(
        core::SceneParser &parser,
        const libconfig::Setting &config) const
    {
        try {
            const math::Vector3d apex = core::SceneParser::buildVector3d(config, true, "apex");
            const double radius = core::SceneParser::buildDouble(config, "radius");
            const double height = core::SceneParser::buildDouble(config, "height");

            std::unique_ptr<core::IMaterial> ptr = parser.buildMaterial(config, "material");
            const math::MatrixTransformation trans = core::SceneParser::buildMatrixTransformation(config, "transformations");
            return std::make_unique<LimitedConeEntity>(apex.toPoint(), radius, height, std::make_unique<core::MaterialAccesser>(std::move(ptr)), trans);

        } catch (const std::exception &e) {
            throw LimitedConeEntityFactoryException("Impossible to build limited cone at '" + config.getPath() + "'", e);
        }
    }
}
