/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** LimitedCylinderEntityFactory
*/

#include "factories/LimitedCylinderEntityFactory.hpp"

namespace primitivePL {

std::unique_ptr<core::IEntity> LimitedCylinderEntityFactory::build(const libconfig::Setting &config)
{
    (void)config;
    return std::make_unique<LimitedCylinderEntity>();
}

}
