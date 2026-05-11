/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** IRenderer
*/

#ifndef IRENDERER_HPP
    #define IRENDERER_HPP

    #include <future>

    #include "core/Scene.hpp"
    #include "core/Canva.hpp"

namespace core {

    class IRenderer {
    public:
        virtual ~IRenderer() = default;

        virtual std::future<void> render(const Scene &scene, Canva &canva) = 0;
    };

}

#endif //IRENDERER_HPP