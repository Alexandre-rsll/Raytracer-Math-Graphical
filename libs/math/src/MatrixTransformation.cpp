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

    double MatrixTransformation::get(const std::size_t row, const std::size_t col) const noexcept
    {
        return _values[row * 4 + col];
    }

    void MatrixTransformation::set(const std::size_t row, const std::size_t col,
        const double value) noexcept
    {
        _values[row * 4 + col] = value;
    }
}
