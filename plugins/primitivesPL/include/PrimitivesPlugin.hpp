/*
** EPITECH PROJECT, 2026
** core
** File description:
** PrimitivePlugin
*/

#ifndef PRIMITIVEPLUGIN_HPP
    #define PRIMITIVEPLUGIN_HPP

    #include <iostream>

    #include "core/IPlugin.hpp"

namespace primitivePL {

    static const std::string PLUGIN_NAME = "PrimitivePL";

    class PrimitivesPlugin : public core::IPlugin {
    public:
        void load(core::Registries &registries) override;
        void initialize(cli::CLIManager &cliManager) override;
        [[nodiscard]] const std::string &getName() const override;
        void start(core::IEngineAPI &api) override;
        void stop() override;
        void waitEnd() override;
        [[nodiscard]] bool isFinished() const override;
    };

}

#endif //PRIMITIVEPLUGIN_HPP