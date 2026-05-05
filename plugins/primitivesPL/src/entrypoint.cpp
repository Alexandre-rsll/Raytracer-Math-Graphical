/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** entrypoint
*/

#include <memory>

#include "raytracer/IPlugin.hpp"
#include "PrimitivePlugin.hpp"

extern "C" {

    raytracer::IPlugin *buildInstance()
    {
        return new primitivePL::PrimitivePlugin();
    }
}
