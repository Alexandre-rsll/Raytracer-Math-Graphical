/*
** EPITECH PROJECT, 2026
** bsOpenCL
** File description:
** MathUtil
*/

#include "math/MathUtil.hpp"

namespace math {
    double MathUtil::degToRad(const double degrees) noexcept
    {
        return degrees * PI / 180.0;

    }

    double MathUtil::RadToDeg(const double radian) noexcept
    {
        return radian * 180 / PI;
    }
}
