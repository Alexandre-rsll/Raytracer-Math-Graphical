/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** IRenderer
*/

#ifndef IRENDERER_HPP
    #define IRENDERER_HPP

    #include "Scene.hpp"

namespace raytracer {

    class IRenderer {
    public:
        virtual ~IRenderer() = default;

        virtual void render(const Scene &scene, Canva &canva) = 0;
    };

}

#endif //IRENDERER_HPP