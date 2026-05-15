#ifndef RAYTRACER_DEFAULTRENDERER_HPP
#define RAYTRACER_DEFAULTRENDERER_HPP

#include <atomic>
#include <cstdint>
#include <future>

#include "cli/CLIManager.hpp"
#include "core/IRenderer.hpp"
#include "core/Canva.hpp"

namespace core {

    struct Tile {
        unsigned int x0;
        unsigned int y0;
        unsigned int x1;
        unsigned int y1;
    };

    struct RenderStats {
        std::uint64_t raysTraced = 0;
        std::uint64_t sceneHitCalls = 0;
        std::uint64_t shadowRays = 0;

        void reset()
        {
            raysTraced = 0;
            sceneHitCalls = 0;
            shadowRays = 0;
        }

        void merge(const RenderStats &other)
        {
            raysTraced += other.raysTraced;
            sceneHitCalls += other.sceneHitCalls;
            shadowRays += other.shadowRays;
        }
    };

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
        unsigned int _threadCount;

        RenderStats _stats;
        logger::Logger _logger;

        [[nodiscard]]
        Color _traceRay(
            const Scene &scene,
            const Ray &ray,
            int depth,
            RenderStats &stats
        );

        void _processRender(const Scene &scene, Canva &canva);
        void _updateArgs();
    };

}

#endif // RAYTRACER_DEFAULTRENDERER_HPP
