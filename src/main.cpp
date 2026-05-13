/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** main
*/

#include <fstream>

#include "core/dlib/APluginLibrary.hpp"
#include "core/CoreEngine.hpp"
#include "core/renderer/DefaultRenderer.hpp"
#include "core/MaterialAccesser.hpp"

int main(const int argc, char const *const *argv)
{
    core::CoreEngine core;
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

    core.getRegistries().getRendererRegistry().addToRegistry("default", std::make_unique<core::DefaultRenderer>());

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
    core.startPlugins();

    const std::string &scenePath = core.getCLIManager().getConfig("scene").value.value();

    std::unique_ptr<core::Scene> scene;

    try {
        scene = core.getSceneParser().buildScene(scenePath);
    } catch (const std::exception &e) {
        std::cerr << "Error while building scene: " << e.what() << std::endl;
        return 84;
    }

    std::future<void> future;
    try {
        auto &rendererName = core.getCLIManager().getConfig("renderer").value.value();
        auto &renderer = core.getRegistries().getRendererRegistry().get(rendererName);

        future = std::async(std::launch::async, [&]() {
            renderer.render(*scene, core.getCanva()).wait();
            std::ofstream file(scenePath + ".ppm");
            file << core.getCanva();
            file.close();

        });
    } catch (const std::exception &e) {
        std::cerr << "Error while rendering: " << e.what() << std::endl;
    }

    do {
        core.processMainThreadTasks();
    } while (!core.arePluginsFinished());
    core.waitPlugins();
    future.wait();
    return 0;
}
