/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** LimitedConeEntityFactory
*/

#include "factories/LimitedConeEntityFactory.hpp"

namespace primitivePL {

std::unique_ptr<core::IEntity> LimitedConeEntityFactory::build(const libconfig::Setting &config)
{
    (void)config;
    return std::make_unique<LimitedConeEntity>();
}

}
