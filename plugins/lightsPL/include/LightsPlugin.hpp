/*
** EPITECH PROJECT, 2026
** core
** File description:
** LightsPlugin
*/

#ifndef LIGHTSPLUGIN_HPP
    #define LIGHTSPLUGIN_HPP

    #include "core/IPlugin.hpp"

namespace lightsPL {

    static constexpr std::string PLUGIN_NAME = "LightsPL";

    class LightsPlugin : public core::IPlugin {
    public:
        explicit LightsPlugin() = default;
        ~LightsPlugin() override = default;

        void load(core::Registries &registries) override;
        void initialize(cli::CLIManager &cliManager) override;
        [[nodiscard]] const std::string &getName() const override;
        void start(core::IEngineAPI &api) override;
        void stop() override;
        void waitEnd() override;
        [[nodiscard]] bool isFinished() const override;
    };

}

#endif //LIGHTSPLUGIN_HPP