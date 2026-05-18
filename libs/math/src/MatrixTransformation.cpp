/*
** EPITECH PROJECT, 2026
** Matrix transoformation file
** File description:
** Matrix transoformation file
*/

#include "math/MatrixTransformation.hpp"

#include "math/MathUtil.hpp"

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

    MatrixTransformation MatrixTransformation::rotationX(const double deg) noexcept
    {
        MatrixTransformation matrix;
        double radians = MathUtil::degToRad(deg);
        const double c = std::cos(radians);
        const double s = std::sin(radians);

        matrix.set(1, 1, c);
        matrix.set(1, 2, -s);
        matrix.set(2, 1, s);
        matrix.set(2, 2, c);
        return matrix;
    }

    MatrixTransformation MatrixTransformation::rotationY(const double deg) noexcept
    {
        MatrixTransformation matrix;
        double radians = MathUtil::degToRad(deg);
        const double c = std::cos(radians);
        const double s = std::sin(radians);

        matrix.set(0, 0, c);
        matrix.set(0, 2, s);
        matrix.set(2, 0, -s);
        matrix.set(2, 2, c);
        return matrix;
    }

    MatrixTransformation MatrixTransformation::rotationZ(const double deg) noexcept
    {
        MatrixTransformation matrix;
        double radians = MathUtil::degToRad(deg);
        const double c = std::cos(radians);
        const double s = std::sin(radians);

        matrix.set(0, 0, c);
        matrix.set(0, 1, -s);
        matrix.set(1, 0, s);
        matrix.set(1, 1, c);
        return matrix;
    }

    MatrixTransformation MatrixTransformation::shear(const Vector3d &vx, const Vector3d &vy, const Vector3d &vz) noexcept
    {
        MatrixTransformation matrix;

        matrix.set(0, 1, vx.getY());
        matrix.set(0, 2, vx.getZ());
        matrix.set(1, 0, vy.getX());
        matrix.set(1, 2, vy.getZ());
        matrix.set(2, 0, vz.getX());
        matrix.set(2, 1, vz.getY());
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


    MatrixTransformation MatrixTransformation::inverse() const noexcept
    {
        double aug[4][8];

        for (std::size_t i = 0; i < 4; i++) {
            for (std::size_t j = 0; j < 4; j++)
                aug[i][j] = get(i, j);
            for (std::size_t j = 0; j < 4; j++)
                aug[i][4 + j] = (i == j) ? 1.0 : 0.0;
        }
        for (std::size_t col = 0; col < 4; col++) {
            std::size_t pivot = col;
            for (std::size_t row = col + 1; row < 4; row++)
                if (std::abs(aug[row][col]) > std::abs(aug[pivot][col]))
                    pivot = row;
            if (pivot != col)
                for (std::size_t j = 0; j < 8; j++)
                    std::swap(aug[col][j], aug[pivot][j]);
            double d = aug[col][col];
            if (std::abs(d) < 1e-12)
                continue;
            for (std::size_t j = 0; j < 8; j++)
                aug[col][j] /= d;
            for (std::size_t row = 0; row < 4; row++) {
                if (row == col)
                    continue;
                double f = aug[row][col];
                for (std::size_t j = 0; j < 8; j++)
                    aug[row][j] -= f * aug[col][j];
            }
        }
        std::array<double, 16> result{};
        for (std::size_t i = 0; i < 4; i++)
            for (std::size_t j = 0; j < 4; j++)
                result[i * 4 + j] = aug[i][4 + j];
        return MatrixTransformation(result);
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
