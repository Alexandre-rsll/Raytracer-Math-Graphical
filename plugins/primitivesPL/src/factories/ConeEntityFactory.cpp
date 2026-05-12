/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** ConeEntityFactory
*/

#include "factories/ConeEntityFactory.hpp"

namespace primitivePL {

std::unique_ptr<core::IEntity> ConeEntityFactory::build(const libconfig::Setting &config)
{
    (void)config;
    return std::make_unique<ConeEntity>();
}

}
