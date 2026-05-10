/*
** EPITECH PROJECT, 2026
** bsOpenCL
** File description:
** MathUtil
*/

#ifndef MATHUTIL_HPP
    #define MATHUTIL_HPP

    #include <limits>

namespace math {
    static inline constexpr double INFINITE = std::numeric_limits<double>::infinity();
    static inline constexpr double PI = 3.1415926535897932385;


    class MathUtil {
    public:
        ~MathUtil() = default;
        MathUtil() = delete;

        static double degToRad(double degrees) noexcept;
        static double RadToDeg(double radian) noexcept;
    };

}

#endif //MATHUTIL_HPP
