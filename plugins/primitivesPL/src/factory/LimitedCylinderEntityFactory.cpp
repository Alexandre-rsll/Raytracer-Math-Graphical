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
            const math::Vector3d apex = core::SceneParser::buildVector3d(config, true, "baseCenter");
            double radius = core::SceneParser::buildDouble(config, "radius");
            double height = core::SceneParser::buildDouble(config, "height");

            std::unique_ptr<core::IMaterial> ptr = parser.buildMaterial(config, "material");
            return std::make_unique<LimitedCylinderEntity>(apex.toPoint(), radius, height, std::make_unique<core::MaterialAccesser>(std::move(ptr)));

        } catch (const std::exception &e) {
            throw LimitedCylinderEntityFactoryException("Impossible to build limited cylinder at '" + config.getPath() + "'", e);
        }
    }
}
