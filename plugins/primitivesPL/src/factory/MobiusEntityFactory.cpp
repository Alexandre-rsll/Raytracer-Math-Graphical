/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** MobiusEntityFactory
*/

#include "factory/MobiusEntityFactory.hpp"
#include "entity/MobiusEntity.hpp"

namespace primitivesPL {
    std::unique_ptr<core::IEntity> MobiusEntityFactory::build(
        core::SceneParser &parser,
        const libconfig::Setting &config) const
    {
        try {
            const math::Vector3d center = core::SceneParser::buildVector3d(config, true, "center");
            const double radius = core::SceneParser::buildDouble(config, "radius");
            const double width = core::SceneParser::buildDouble(config, "width");

            std::unique_ptr<core::IMaterial> ptr = parser.buildMaterial(config, "material");
            const math::MatrixTransformation trans = core::SceneParser::buildMatrixTransformation(config, "transformations");
            return std::make_unique<MobiusEntity>(center.toPoint(), radius, width, std::make_unique<core::MaterialAccesser>(std::move(ptr)), trans);

        } catch (const std::exception &e) {
            throw MobiusEntityFactoryException("Impossible to build mobius at '" + config.getPath() + "'", e);
        }
    }
}
