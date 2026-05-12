/*
** EPITECH PROJECT, 2026
** Matrix transoformation file
** File description:
** Matrix transoformation file
*/

#include "MatrixTransformation.hpp"

namespace math {
    MatrixTransformation::MatrixTransformation() noexcept : _values{}
    {
        set(0, 0, 1.0);
        set(1, 1, 1.0);
        set(2, 2, 1.0);
        set(3, 3, 1.0);
    }

    MatrixTransformation::MatrixTransformation(const std::array<double, 16> &values) noexcept
        : _values(values)
    {
    }

    MatrixTransformation MatrixTransformation::identity() noexcept
    {
        return MatrixTransformation();
    }
}
