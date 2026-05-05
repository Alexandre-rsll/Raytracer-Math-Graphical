/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** main
*/

#include <iostream>

#include "raytracer/APluginLibrary.hpp"
#include "raytracer/UnixPluginLibrary.hpp"

int main(const int argc, char const *const *argv)
{
    (void) argc;
    (void) argv;

    try {
        raytracer::APluginLibrary *plib =  reinterpret_cast<raytracer::APluginLibrary *>(new raytracer::UnixPluginLibrary());
        plib->load("plugins/libprimitivesPL.so");
        raytracer::IPlugin &plugin = plib->getInstance();
        raytracer::Registries reg;
        plugin.load(reg);
        plib->unload();
    } catch (const raytracer::PluginLibraryException &e) {
        std::cout << e.what() << std::endl;
    }


    std::cout << "Hello World!" << std::endl;
    return 0;
}
