/*
** EPITECH PROJECT, 2026
** Matrix transoformation file
** File description:
** Matrix transoformation file
*/

#include "math/MatrixTransformation.hpp"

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

    double MatrixTransformation::get(const std::size_t row, const std::size_t col) const noexcept
    {
        return _values[row * 4 + col];
    }

    void MatrixTransformation::set(const std::size_t row, const std::size_t col,
        const double value) noexcept
    {
        _values[row * 4 + col] = value;
    }


    MatrixTransformation MatrixTransformation::translation(const Vector3d &offset) noexcept
    {
        MatrixTransformation matrix;

        matrix.set(0, 3, offset.getX());
        matrix.set(1, 3, offset.getY());
        matrix.set(2, 3, offset.getZ());
        return matrix;
    }

    MatrixTransformation MatrixTransformation::scale(const Vector3d &factor) noexcept
    {
        MatrixTransformation matrix;

        matrix.set(0, 0, factor.getX());
        matrix.set(1, 1, factor.getY());
        matrix.set(2, 2, factor.getZ());
        return matrix;
    }

    MatrixTransformation MatrixTransformation::rotationX(const double radians) noexcept
    {
        MatrixTransformation matrix;
        const double c = std::cos(radians);
        const double s = std::sin(radians);

        matrix.set(1, 1, c);
        matrix.set(1, 2, -s);
        matrix.set(2, 1, s);
        matrix.set(2, 2, c);
        return matrix;
    }

    MatrixTransformation MatrixTransformation::rotationY(const double radians) noexcept
    {
        MatrixTransformation matrix;
        const double c = std::cos(radians);
        const double s = std::sin(radians);

        matrix.set(0, 0, c);
        matrix.set(0, 2, s);
        matrix.set(2, 0, -s);
        matrix.set(2, 2, c);
        return matrix;
    }

    MatrixTransformation MatrixTransformation::rotationZ(const double radians) noexcept
    {
        MatrixTransformation matrix;
        const double c = std::cos(radians);
        const double s = std::sin(radians);

        matrix.set(0, 0, c);
        matrix.set(0, 1, -s);
        matrix.set(1, 0, s);
        matrix.set(1, 1, c);
        return matrix;
    }

    MatrixTransformation MatrixTransformation::operator*(const MatrixTransformation &other) const noexcept
    {
        MatrixTransformation result(std::array<double, 16>{});

        for (std::size_t row = 0; row < 4; row++) {
            for (std::size_t col = 0; col < 4; col++) {
                double value = 0.0;

                for (std::size_t i = 0; i < 4; i++)
                    value += get(row, i) * other.get(i, col);
                result.set(row, col, value);
            }
        }
        return result;
    }

    MatrixTransformation MatrixTransformation::transposed() const noexcept
    {
        MatrixTransformation result(std::array<double, 16>{});

        for (std::size_t row = 0; row < 4; row++) {
            for (std::size_t col = 0; col < 4; col++)
                result.set(row, col, get(col, row));
        }
        return result;
    }

    Vector3d MatrixTransformation::transformVector(const Vector3d &vector) const noexcept
    {
        const double x = vector.getX();
        const double y = vector.getY();
        const double z = vector.getZ();

        return Vector3d(
            get(0, 0) * x + get(0, 1) * y + get(0, 2) * z,
            get(1, 0) * x + get(1, 1) * y + get(1, 2) * z,
            get(2, 0) * x + get(2, 1) * y + get(2, 2) * z);
    }


    Point3d MatrixTransformation::transformPoint(const Point3d &point) const noexcept
    {
        const double x = point.getX();
        const double y = point.getY();
        const double z = point.getZ();
        const double w = get(3, 0) * x + get(3, 1) * y + get(3, 2) * z + get(3, 3);

        if (w == 0.0 || w == 1.0) {
            return Point3d(
                get(0, 0) * x + get(0, 1) * y + get(0, 2) * z + get(0, 3),
                get(1, 0) * x + get(1, 1) * y + get(1, 2) * z + get(1, 3),
                get(2, 0) * x + get(2, 1) * y + get(2, 2) * z + get(2, 3));
        }
        return Point3d(
            (get(0, 0) * x + get(0, 1) * y + get(0, 2) * z + get(0, 3)) / w,
            (get(1, 0) * x + get(1, 1) * y + get(1, 2) * z + get(1, 3)) / w,
            (get(2, 0) * x + get(2, 1) * y + get(2, 2) * z + get(2, 3)) / w);
    }
}
