/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** entrypoint
*/

#include "TexturesPlugin.hpp"

extern "C" {

    #ifdef _WIN32
    __declspec(dllexport) 
    #endif //_WIN32
    core::IPlugin *buildInstance()
    {
        return new texturesPL::TexturesPlugin();
    }
}
