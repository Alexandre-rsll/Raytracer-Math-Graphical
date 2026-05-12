/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** PlaneEntityFactory
*/

#include "factories/PlaneEntityFactory.hpp"

namespace primitivePL {

std::unique_ptr<core::IEntity> PlaneEntityFactory::build(const libconfig::Setting &config)
{
    (void)config;
    return std::make_unique<PlaneEntity>();
}

}
