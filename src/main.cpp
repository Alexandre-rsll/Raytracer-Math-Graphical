/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** main
*/

#include "raytracer/APluginLibrary.hpp"
#include "raytracer/CoreEngine.hpp"
#include "raytracer/PluginLibraryFactory.hpp"
#include "raytracer/Canva.hpp"


int main(const int argc, char const *const *argv)
{
    raytracer::CoreEngine core;
    std::vector<std::string> params;

    core.getCLIManager().registerConfigOption(
        cli::CLIOptionBuilder()
        .setKey("scene")
        .setReducedKey("s")
        .setIsOptional(false)
        .setHasValue(true)
        .build()
    );

    core.getCLIManager().registerConfigOption(
    cli::CLIOptionBuilder()
    .setKey("renderer")
    .setReducedKey("e")
    .setIsOptional(true)
    .setHasValue(true)
    .setDefaultValue("default")
    .build()
);
    params.emplace_back("--scene");
    for (std::uint32_t i = 1; i < argc; i++) {
        params.emplace_back(argv[i]);
    }

    core.loadPlugins("plugins");
    try {
        core.initialize(params);
    } catch (const cli::CLIManagerException &e) {
        std::cerr << "Bad usage: " << e.what() << std::endl;
        return 84;
    } catch (const std::exception &e) {
        std::cerr << "Error while initialization: " << e.what() << std::endl;
        return 84;
    }
    core.enablePlugins();
    try {
        core.run();
    } catch (const std::exception &e) {
        std::cerr << "Error while running program: " << e.what() << std::endl;
        return 84;
    }
    return 0;
}
