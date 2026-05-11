/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** TorusEntity
*/

#ifndef TORUSENTITY_HPP
    #define TORUSENTITY_HPP

    #include "primitives/APrimitive.hpp"

namespace primitivePL {

    class TorusEntity : public APrimitive {
    public:
        explicit TorusEntity(double R = 1.0, double r = 0.4) noexcept : _R(R), _r(r) {}

    protected:
        bool intersectLocal(const core::Ray &ray, core::RayCollision &hit) const noexcept override;

    private:
        double _R;
        double _r;
    };

}

#endif // TORUSENTITY_HPP
