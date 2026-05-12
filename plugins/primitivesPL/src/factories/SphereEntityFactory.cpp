/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** SphereEntityFactory
*/

#include "factories/SphereEntityFactory.hpp"

namespace primitivePL {

std::unique_ptr<core::IEntity> SphereEntityFactory::build(const libconfig::Setting &config)
{
    (void)config;
    return std::make_unique<SphereEntity>();
}

}
