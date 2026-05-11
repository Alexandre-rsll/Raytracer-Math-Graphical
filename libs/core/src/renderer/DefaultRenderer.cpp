/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** DefaultRenderer
*/

#include "core/renderer/DefaultRenderer.hpp"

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
                            u,
                            v,
                            0
                            ));
                        Ray ray = camera.getRay(u, v);
                        RayCollision collision;
                        for (const std::unique_ptr<IEntity> &entity : scene.getEntities()) {
                            if (entity->hit(ray, math::Interval(0, math::INFINITE), collision)) {
                                canva.pushPixel(x, y, Color(
                                    u,
                                    v,
                                    1
                                    ));
                            }
                        }
                    }
                }
        });
    }
}
