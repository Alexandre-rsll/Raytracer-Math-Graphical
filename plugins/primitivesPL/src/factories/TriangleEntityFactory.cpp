/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** TriangleEntityFactory
*/

#include "factories/TriangleEntityFactory.hpp"

namespace primitivePL {

std::unique_ptr<core::IEntity> TriangleEntityFactory::build(const libconfig::Setting &config)
{
    (void)config;
    return std::make_unique<TriangleEntity>();
}

}
