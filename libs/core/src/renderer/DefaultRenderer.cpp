/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** DefaultRenderer
*/

#include <algorithm>
#include <atomic>
#include <chrono>
#include <future>
#include <iomanip>
#include <thread>
#include <vector>

#include "core/renderer/DefaultRenderer.hpp"
#include "core/Ray.hpp"
#include "core/IMaterial.hpp"
#include "core/helper/VectorHelper.hpp"

namespace core {

    DefaultRenderer::DefaultRenderer(const cli::CLIManager &cliManager) :
        _cliManager(cliManager),
        _maxDepth(8),
        _samplePerPixel(128),
        _threadCount(std::thread::hardware_concurrency())
    {}

    Color DefaultRenderer::_traceRay(
        const Scene &scene,
        const Ray &ray,
        int depth,
        RenderStats &stats
    )
    {
        ++stats.raysTraced;

        if (depth <= 0)
            return Color{0.0, 0.0, 0.0};

        HitRecord hit;

        ++stats.sceneHitCalls;

        if (!scene.hit(ray, math::Interval(0.0001, math::INFINITE), hit)) {
            return scene.getBgColor();
        }

        const IMaterial *material = hit.material;

        if (material == nullptr)
            return Color{1.0, 0.0, 1.0};

        MaterialContext ctx {
            .incomingRay = ray,
            .hit = hit
        };

        const Color emitted = material->emitted(hit);

        MaterialSample sample;

        if (!material->scatter(ctx, sample) || !sample.scattered)
            return emitted;

        Color bounced = _traceRay(
            scene,
            sample.scatteredRay,
            depth - 1,
            stats
        );

        if (sample.isSpecular) {
            return emitted + sample.attenuation * bounced;
        }

        const Color ambientLighting =
            material->evaluate(ctx, hit.normal)
            * scene.getAmbient()
            * math::PI;

        Color directLighting{0.0, 0.0, 0.0};

        for (const auto &light : scene.getLights()) {
            LightSample lightSample;

            if (!light->sample(hit.point, lightSample))
                continue;

            Ray shadowRay(
                hit.point + hit.normal * 0.0001,
                lightSample.directionToLight
            );

            HitRecord shadowHit;

            ++stats.shadowRays;

            Color shadowTransmittance{1.0, 1.0, 1.0};
            Ray currentShadowRay = shadowRay;
            double remainingDistance = lightSample.distance;

            while (scene.hit(
                    currentShadowRay,
                    math::Interval(0.0001, remainingDistance - 0.0001),
                    shadowHit
                )
            ) {
                if (shadowHit.material == nullptr || !shadowHit.material->isTransparent()) {
                    shadowTransmittance = Color{0.0, 0.0, 0.0};
                    break;
                }

                shadowTransmittance = shadowTransmittance * shadowHit.material->transparencyColor(shadowHit);

                currentShadowRay = Ray(
                    shadowHit.point + currentShadowRay.getDirection() * 0.001,
                    currentShadowRay.getDirection()
                );

                remainingDistance -= 0.001;
            }

            if (shadowTransmittance.r() <= 0.0 &&
                shadowTransmittance.g() <= 0.0 &&
                shadowTransmittance.b() <= 0.0
            ) {
                continue;
            }

            const double cosTheta = std::max(
                0.0,
                hit.normal.dot(lightSample.directionToLight)
            );

            directLighting +=
                material->evaluate(ctx, lightSample.directionToLight)
                * lightSample.radiance
                * shadowTransmittance
                * cosTheta;
        }

        if (sample.pdf <= 0.0)
            return emitted + ambientLighting + directLighting;

        const double cosTheta = std::max(
            0.0,
            hit.normal.dot(sample.scatteredRay.getDirection())
        );

        const Color indirect =
            material->evaluate(ctx, sample.scatteredRay.getDirection())
            * bounced
            * cosTheta
            / sample.pdf;

        return emitted
            + ambientLighting
            + directLighting
            + indirect;
    }

    void DefaultRenderer::_updateArgs()
    {
        try {
            const std::string str = _cliManager.getConfig("spp").value.value();
            _samplePerPixel = std::stoi(str);
        } catch (const std::exception &e) {
            throw cli::CLIManagerException("Impossible to parse spp arg", e);
        }
        if (_samplePerPixel <= 0) {
            throw cli::CLIManagerException("--spp cannot be <= 0");
        }
        try {
            const std::string str = _cliManager.getConfig("max-depth").value.value();
            _maxDepth = std::stoi(str);
        } catch (const std::exception &e) {
            throw cli::CLIManagerException("Impossible to parse max-depth arg", e);
        }
        if (_samplePerPixel <= 0) {
            throw cli::CLIManagerException("--max-depth cannot be <= 0");
        }
        try {
            if (_cliManager.hasConfig("threads")) {
                const auto &config = _cliManager.getConfig("threads");

                if (config.value.has_value()) {
                    const std::string str = config.value.value();

                    _threadCount = static_cast<unsigned int>(std::stoi(str));
                }
            }

        } catch (const std::exception &e) {
            throw cli::CLIManagerException("Impossible to parse threads arg", e);
        }

        if (_threadCount == 0)
            throw cli::CLIManagerException("--threads cannot be <= 0");
    }

    void DefaultRenderer::_processRender(
        const Scene &scene,
        Canva &canva)
    {
        constexpr unsigned int TILE_SIZE = 32;

        const unsigned int w = canva.getWidth();
        const unsigned int h = canva.getHeight();
        const Camera &camera = scene.getCamera();

        _stats.reset();

        std::vector<Tile> tiles;

        for (unsigned int y = 0; y < h; y += TILE_SIZE) {
            for (unsigned int x = 0; x < w; x += TILE_SIZE) {
                tiles.push_back({
                    x,
                    y,
                    std::min(x + TILE_SIZE, w),
                    std::min(y + TILE_SIZE, h)
                });
            }
        }

        const unsigned int threadCount =
            std::max(1u, std::thread::hardware_concurrency());

        std::atomic<std::size_t> nextTile{0};

        std::vector<std::thread> workers;
        std::vector<RenderStats> threadStats(threadCount);

        workers.reserve(threadCount);

        const auto start = std::chrono::high_resolution_clock::now();

        for (unsigned int t = 0; t < threadCount; ++t) {
            workers.emplace_back([&, t]() {
                RenderStats localStats;

                while (true) {
                    const std::size_t tileIndex =
                        nextTile.fetch_add(1, std::memory_order_relaxed);

                    if (tileIndex >= tiles.size())
                        break;

                    const Tile &tile = tiles[tileIndex];

                    for (unsigned int y = tile.y0; y < tile.y1; ++y) {
                        for (unsigned int x = tile.x0; x < tile.x1; ++x) {
                            Color pixelColor{0.0, 0.0, 0.0};

                            for (int s = 0; s < _samplePerPixel; ++s) {
                                const double u = (
                                        static_cast<double>(x)
                                        + helper::VectorHelper::randomDouble(0.0, 1.0)
                                    ) / static_cast<double>(w - 1);

                                const double v = (
                                        static_cast<double>(y)
                                        + helper::VectorHelper::randomDouble(0.0, 1.0)
                                    ) / static_cast<double>(h - 1);

                                Ray ray = camera.getRay(u, v);
                                pixelColor += _traceRay(scene, ray, _maxDepth, localStats);
                            }

                            pixelColor = pixelColor / _samplePerPixel;
                            pixelColor.clamp();
                            canva.pushPixel(x, y, pixelColor);
                        }
                    }
                }

                threadStats[t] = localStats;
            });
        }

        for (auto &worker : workers)
            worker.join();

        for (const RenderStats &stats : threadStats)
            _stats.merge(stats);

        const auto end = std::chrono::high_resolution_clock::now();

        const auto elapsedNs =
            std::chrono::duration_cast<std::chrono::nanoseconds>(
                end - start
            ).count();

        const auto rays = _stats.raysTraced;

        const double seconds =
            static_cast<double>(elapsedNs) / 1'000'000'000.0;

        const double mraysPerSecond =
            rays > 0
                ? static_cast<double>(rays) / seconds / 1'000'000.0
                : 0.0;

        _logger.info()
            << std::fixed
            << std::setprecision(2)
            << "Render time: "
            << seconds
            << " s"
            << std::endl;

        _logger.info()
            << "Rays traced: "
            << rays
            << std::endl;

        _logger.info()
            << "Average ray cost: "
            << (rays > 0 ? static_cast<double>(elapsedNs) / static_cast<double>(rays) : 0.0)
            << " ns/ray"
            << std::endl;

        _logger.info()
            << "Throughput: "
            << mraysPerSecond
            << " Mrays/s"
            << std::endl;

        _logger.info()
            << "Scene hit calls: "
            << _stats.sceneHitCalls
            << std::endl;

        _logger.info()
            << "Shadow rays: "
            << _stats.shadowRays
            << std::endl;

        _logger.info()
            << "Threads used: "
            << threadCount
            << std::endl;

        _logger.info()
            << "Tiles: "
            << tiles.size()
            << std::endl;
    }

    std::future<void> DefaultRenderer::render(
        const Scene &scene,
        Canva &canva)
    {
        _updateArgs();

        const int finalSpp = _samplePerPixel;
        const int finalDepth = _maxDepth;

        return std::async(
            std::launch::async,
            [this, &scene, &canva, finalSpp, finalDepth]()
            {
                _samplePerPixel = 8;
                _maxDepth = 4;

                if (finalDepth > _maxDepth && finalSpp > _samplePerPixel) {
                    _logger.info()
                        << "Starting preview render..."
                        << std::endl;

                    _processRender(scene, canva);
                }
                _samplePerPixel = finalSpp;
                _maxDepth = finalDepth;

                _logger.info()
                    << "Starting final render..."
                    << std::endl;

                _processRender(scene, canva);
            }
        );
    }

}
