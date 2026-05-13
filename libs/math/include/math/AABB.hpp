/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** AABB
*/

#ifndef RAYTRACER_AABB_HPP
    #define RAYTRACER_AABB_HPP

    #include "math/Point3X.hpp"
namespace math {

    struct AABB {
        Point3d min;
        Point3d max;
    };

}

#endif //RAYTRACER_AABB_HPP
