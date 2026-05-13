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

    static Color traceRay(
        const Scene &scene,
        const Ray &ray,
        int depth
    )
    {
        if (depth <= 0)
            return Color{0.0, 0.0, 0.0};

        HitRecord hit;

        if (!scene.hit(ray, math::Interval(0.0001, math::INFINITE), hit))
            return Color{0.1, 0.1, 0.1}; //TODO REPLACE BY THE SCENE BG

        const IMaterial *material = hit.material;

        if (material == nullptr)
            return Color{1.0, 0.0, 1.0};

        MaterialContext ctx {
            .incomingRay = ray,
            .hit = hit
        };

        Color emitted = material->emitted(hit);

        Color ambientLighting =
            material->evaluate(ctx, hit.normal) * scene.getAmbient() * math::PI;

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

            directLighting +=
                material->evaluate(ctx, lightSample.directionToLight)
                * lightSample.radiance;
        }

        MaterialSample sample;

        if (!material->scatter(ctx, sample) || !sample.scattered)
            return emitted + ambientLighting + directLighting;

        Color bounced = traceRay(scene, sample.scatteredRay, depth - 1);

        double cosTheta = std::max(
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

    std::future<void> DefaultRenderer::render(
        const Scene &scene,
        Canva &canva
    )
    {
        return std::async(
            std::launch::async,
            [&scene, &canva]()
            {
                const unsigned int w = canva.getWidth();
                const unsigned int h = canva.getHeight();
                const Camera &camera = scene.getCamera();
                canva.clear();

                for (unsigned int y = 0; y < h; ++y) {
                    for (unsigned int x = 0; x < w; ++x) {
                        constexpr int SAMPLES_PER_PIXEL = 64;
                        constexpr int MAX_DEPTH = 8;

                        Color pixelColor{0.0, 0.0, 0.0};

                        for (int s = 0; s < SAMPLES_PER_PIXEL; ++s) {
                            double u =
                                (static_cast<double>(x) + helper::VectorHelper::randomDouble(0.0, 1.0))
                                / static_cast<double>(w - 1);

                            double v =
                                (static_cast<double>(y) + helper::VectorHelper::randomDouble(0.0, 1.0))
                                / static_cast<double>(h - 1);

                            Ray ray = camera.getRay(u, v);

                            pixelColor += traceRay(scene, ray, MAX_DEPTH);
                        }

                        pixelColor = pixelColor / static_cast<double>(SAMPLES_PER_PIXEL);
                        pixelColor.clamp();

                        canva.pushPixel(x, y, pixelColor);
                    }
                }
            }
        );
    }

}
