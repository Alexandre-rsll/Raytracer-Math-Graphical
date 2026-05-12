/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** TorusEntityFactory
*/

#include "factories/TorusEntityFactory.hpp"

namespace primitivePL {

std::unique_ptr<core::IEntity> TorusEntityFactory::build(const libconfig::Setting &config)
{
    (void)config;
    return std::make_unique<TorusEntity>();
}

}
