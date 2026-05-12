/*
** EPITECH PROJECT, 2026
** core
** File description:
** entrypoint
*/

#include "MaterialsPlugin.hpp"
#include "core/IPlugin.hpp"

extern "C" {

    #ifdef _WIN32
    __declspec(dllexport) 
    #endif //_WIN32
    core::IPlugin *buildInstance()
    {
        return new materialsPL::MaterialsPlugin();
    }
}
