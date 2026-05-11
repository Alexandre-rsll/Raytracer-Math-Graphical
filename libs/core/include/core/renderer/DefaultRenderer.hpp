/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** DefaultRenderer
*/

#ifndef RAYTRACER_DEFAULTRENDERER_HPP
    #define RAYTRACER_DEFAULTRENDERER_HPP

    #include "core/IRenderer.hpp"
    #include "core/Canva.hpp"

namespace core {

    class DefaultRenderer : public IRenderer {
    public:
        explicit DefaultRenderer() = default;
        ~DefaultRenderer() override = default;

        std::future<void> render(const Scene &scene, Canva &canva) override;

    };

}

#endif //RAYTRACER_DEFAULTRENDERER_HPP
