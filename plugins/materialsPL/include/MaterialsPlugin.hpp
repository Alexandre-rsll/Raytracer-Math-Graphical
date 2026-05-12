/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** MaterialsPL
*/

#ifndef RAYTRACER_MATERIALSPLUGIN_HPP
    #define RAYTRACER_MATERIALSPLUGIN_HPP

    #include "core/IPlugin.hpp"

namespace materialsPL {
    static constexpr std::string PLUGIN_NAME = "MaterialsPL";

    class MaterialsPlugin : public core::IPlugin{
    public:
        explicit MaterialsPlugin() = default;
        ~MaterialsPlugin() override = default;

        void initialize(cli::CLIManager &cliManager) override;
        void load(core::Registries &registries) override;
        void start(core::IEngineAPI &api) override;
        void stop() override;
        void waitEnd() override;
        [[nodiscard]] bool isFinished() const override;

        [[nodiscard]] const std::string &getName() const override;



    };

}

#endif //RAYTRACER_MATERIALSPLUGIN_HPP
