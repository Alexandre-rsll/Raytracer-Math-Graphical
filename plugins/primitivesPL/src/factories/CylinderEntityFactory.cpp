/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** CylinderEntityFactory
*/

#include "factories/CylinderEntityFactory.hpp"

namespace primitivePL {

std::unique_ptr<core::IEntity> CylinderEntityFactory::build(const libconfig::Setting &config)
{
    (void)config;
    return std::make_unique<CylinderEntity>();
}

}
