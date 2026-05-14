/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** DefaultRenderer
*/

#include <future>

#include "core/renderer/DefaultRenderer.hpp"
#include "core/Ray.hpp"
#include "core/IMaterial.hpp"
#include "core/helper/VectorHelper.hpp"

namespace core {
    DefaultRenderer::DefaultRenderer(const cli::CLIManager &cliManager) : _cliManager(cliManager) {}

    Color DefaultRenderer::_traceRay(
        const Scene &scene,
        const Ray &ray,
        int depth
    )
    {
        if (depth <= 0)
            return Color{0.0, 0.0, 0.0};

        HitRecord hit;

        if (!scene.hit(ray, math::Interval(0.0001, math::INFINITE), hit))
            return Color{1.0, 1.0, 1.0}; //TODO REPLACE BY THE SCENE BG

        const IMaterial *material = hit.material;

        if (material == nullptr)
            return Color{1.0, 0.0, 1.0};

        MaterialContext ctx {
            .incomingRay = ray,
            .hit = hit
        };

        const Color emitted = material->emitted(hit);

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

            if (scene.hit(
                    shadowRay,
                    math::Interval(0.0001, lightSample.distance - 0.0001),
                    shadowHit
                )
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
                * cosTheta;
        }

        MaterialSample sample;

        if (!material->scatter(ctx, sample) || !sample.scattered)
            return emitted + ambientLighting + directLighting;

        Color bounced = _traceRay(
            scene,
            sample.scatteredRay,
            depth - 1
        );

        if (sample.isSpecular) {
            return emitted
                + ambientLighting
                + directLighting
                + sample.attenuation * bounced;
        }

        if (sample.pdf <= 0.0)
            return emitted + ambientLighting + directLighting;

        const double cosTheta = std::max(
            0.0,
            hit.normal.dot(sample.scatteredRay.getDirection())
        );

        Color indirect =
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
    }

    std::future<void> DefaultRenderer::render(
        const Scene &scene,
        Canva &canva
    )
    {
        _updateArgs();

        return std::async(
            std::launch::async,
            [&]()
            {
                const unsigned int w = canva.getWidth();
                const unsigned int h = canva.getHeight();
                const Camera &camera = scene.getCamera();
                canva.clear();

                for (unsigned int y = 0; y < h; ++y) {
                    for (unsigned int x = 0; x < w; ++x) {

                        Color pixelColor{0.0, 0.0, 0.0};

                        for (int s = 0; s < _samplePerPixel; ++s) {
                            double u =
                                (static_cast<double>(x) + helper::VectorHelper::randomDouble(0.0, 1.0))
                                / static_cast<double>(w - 1);

                            double v =
                                (static_cast<double>(y) + helper::VectorHelper::randomDouble(0.0, 1.0))
                                / static_cast<double>(h - 1);

                            Ray ray = camera.getRay(u, v);

                            pixelColor += _traceRay(scene, ray, _maxDepth);
                        }

                        pixelColor = pixelColor / static_cast<double>(_samplePerPixel);
                        pixelColor.clamp();

                        canva.pushPixel(x, y, pixelColor);
                    }
                }
            }
        );
    }

}
