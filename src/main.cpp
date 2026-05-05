/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** main
*/

#include <iostream>

#include "raytracer/APluginLibrary.hpp"
#include "raytracer/CoreEngine.hpp"
#include "raytracer/PluginLibraryFactory.hpp"

int main(const int argc, char const *const *argv)
{
    raytracer::CoreEngine core;
    std::vector<std::string> params(argc - 1);

    for (std::uint32_t i = 1; i < argc; i++) {
        params.emplace_back(argv[i]);
    }

    core.initialize(params);
    core.loadPlugins("plugins");
    return 0;
}
