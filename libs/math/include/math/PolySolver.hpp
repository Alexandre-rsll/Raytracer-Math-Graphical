/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** PolySolver
*/

#ifndef POLYSOLVER_HPP
    #define POLYSOLVER_HPP

    #include <vector>

namespace math {

    class PolySolver {
    public:
        PolySolver() = delete;

        static std::vector<double> solveQuadratic(double a, double b, double c) noexcept;
        static std::vector<double> solveCubic(double a, double b, double c) noexcept;
        static std::vector<double> solveQuartic(double a, double b, double c, double d) noexcept;
    };

}

#endif // POLYSOLVER_HPP
