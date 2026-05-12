/*
** EPITECH PROJECT, 2026
** core
** File description:
** entrypoint
*/

#include "PrimitivesPlugin.hpp"

extern "C" {

    #ifdef _WIN32
    __declspec(dllexport) 
    #endif //_WIN32
    core::IPlugin *buildInstance()
    {
        return new primitivePL::PrimitivesPlugin();
    }
}
