/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** DefaultRenderer
*/

#ifndef RAYTRACER_DEFAULTRENDERER_HPP
    #define RAYTRACER_DEFAULTRENDERER_HPP

    #include "cli/CLIManager.hpp"
    #include "core/IRenderer.hpp"
    #include "core/Canva.hpp"

namespace core {

    class DefaultRenderer : public IRenderer {
    public:
        explicit DefaultRenderer(const cli::CLIManager &cliManager);
        ~DefaultRenderer() override = default;

        [[nodiscard]]
        std::future<void> render(const Scene &scene, Canva &canva) override;

    private:
        const cli::CLIManager &_cliManager;
        int _maxDepth;
        int _samplePerPixel;

        [[nodiscard]]
        static Color _traceRay(const Scene &scene, const Ray &ray, int depth);
        void _updateArgs();
    };

}

#endif //RAYTRACER_DEFAULTRENDERER_HPP
