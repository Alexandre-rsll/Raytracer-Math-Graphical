/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** TriangleEntityFactory
*/

#include "factory/TriangleEntityFactory.hpp"
#include "entity/TriangleEntity.hpp"

namespace primitivesPL {
    std::unique_ptr<core::IEntity> TriangleEntityFactory::build(
        core::SceneParser &parser,
        const libconfig::Setting &config) const
    {
        try {
            const math::Vector3d a = core::SceneParser::buildVector3d(config, true, "a");
            const math::Vector3d b = core::SceneParser::buildVector3d(config, true, "b");
            const math::Vector3d c = core::SceneParser::buildVector3d(config, true, "c");

            std::unique_ptr<core::IMaterial> ptr = parser.buildMaterial(config, "material");
            const math::MatrixTransformation trans = core::SceneParser::buildMatrixTransformation(config, "transformations");
            return std::make_unique<TriangleEntity>(
                trans.transformPoint(a.toPoint()),
                trans.transformPoint(b.toPoint()),
                trans.transformPoint(c.toPoint()),
                std::make_unique<core::MaterialAccesser>(std::move(ptr)),
                trans);

        } catch (const std::exception &e) {
            throw TriangleEntityFactoryException("Impossible to build triangle at '" + config.getPath() + "'", e);
        }
    }
}
