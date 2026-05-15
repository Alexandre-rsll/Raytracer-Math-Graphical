/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** ConeEntityFactory
*/

#include "factory/ConeEntityFactory.hpp"
#include "entity/ConeEntity.hpp"

namespace primitivesPL {
    std::unique_ptr<core::IEntity> ConeEntityFactory::build(
        core::SceneParser &parser,
        const libconfig::Setting &config) const
    {
        try {
            const math::Vector3d apex = core::SceneParser::buildVector3d(config, true, "apex");

            auto mat = parser.buildMaterial(config, "material");
            const math::MatrixTransformation trans = core::SceneParser::buildMatrixTransformation(config, "transformations");
            return std::make_unique<ConeEntity>(apex.toPoint(), std::move(mat), trans);

        } catch (const std::exception &e) {
            throw ConeEntityFactoryException("Impossible to build cone at '" + config.getPath() + "'", e);
        }
    }
}
