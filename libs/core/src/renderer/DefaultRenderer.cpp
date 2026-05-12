/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** DefaultRenderer
*/

#include "core/renderer/DefaultRenderer.hpp"
#include "core/Ray.hpp"

namespace core {
    std::future<void> DefaultRenderer::render(const Scene &scene, Canva &canva)
    {
        return std::async(std::launch::async,
            [&scene, &canva]() {
                const unsigned int canvaWidth = canva.getWidth();
                const unsigned int canvaHeight = canva.getHeight();
                const Camera &camera = scene.getCamera();

                for (unsigned int x = 0; x < canvaWidth; ++x) {
                    for (unsigned int y = 0; y < canvaHeight; ++y) {
                        const double u = static_cast<double>(x) / canvaWidth;
                        const double v = static_cast<double>(y) / canvaHeight;
                        canva.pushPixel(x, y, Color(
                            0,
                            0,
                            0
                            ));
                        Ray ray = camera.getRay(u, v);
                        RayCollision collision;

                        if (scene.hit(ray, math::Interval(0, math::INFINITE), collision)) {
                            Color color;
                            if (collision.materialAccesser.has_value()) {
                                color = collision.materialAccesser.value().get().access().getEmitted() * scene.getAmbient();
                            }
                            for (const std::unique_ptr<ILight> &light : scene.getLights()) {
                                Ray lumRay(
                                    collision.hitPoint,
                                    math::Vector3dUtil::normalized(light->getLightDirection(collision.hitPoint))
                                );

                                RayCollision rayCollision;

                                if (!scene.hit(lumRay, math::Interval(0.0001, light->getDistance(collision.hitPoint)), rayCollision)) {
                                    Color tmpColor = light->getIllumination(collision.hitPoint, collision.vecNormal);

                                    if (collision.materialAccesser.has_value()) {
                                        auto scatterResult = collision.materialAccesser.value().get().access().computeScatter(ray.getDirection(), collision);
                                        tmpColor = tmpColor - tmpColor * scatterResult.attenuation;
                                        //scatterResult
                                    }
                                    color += tmpColor;
                                }
                            }
                            color.clamp();
                            canva.pushPixel(x, y, color);
                        }
                    }
                }
        });
    }
}
