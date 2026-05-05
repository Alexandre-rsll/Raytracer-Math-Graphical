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

    #ifdef _WIN32
    __declspec(dllexport) 
    #endif //_WIN32
    raytracer::IPlugin *buildInstance()
    {
        return new primitivePL::PrimitivePlugin();
    }
}
