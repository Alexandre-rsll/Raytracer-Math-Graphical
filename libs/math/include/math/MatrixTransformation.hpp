/*
** EPITECH PROJECT, 2026
** Matrix transoformation file
** File description:
** Matrix transoformation file
*/

#ifndef MATRIX_TRANSFORMATION_HPP
    #define MATRIX_TRANSFORMATION_HPP

    #include <array>
    #include <cmath>
    #include <cstddef>

    #include "Point3X.hpp"
    #include "Vector3X.hpp"

namespace math {

    class MatrixTransformation {
    public:
        MatrixTransformation() noexcept;
        explicit MatrixTransformation(const std::array<double, 16> &values) noexcept;
        ~MatrixTransformation() noexcept = default;

        [[nodiscard]] double get(std::size_t row, std::size_t col) const noexcept;
        void set(std::size_t row, std::size_t col, double value) noexcept;

        [[nodiscard]] static MatrixTransformation translation(const Vector3d &offset) noexcept;
        [[nodiscard]] static MatrixTransformation scale(const Vector3d &factor) noexcept;
        [[nodiscard]] static MatrixTransformation rotationX(double radians) noexcept;
        [[nodiscard]] static MatrixTransformation rotationY(double radians) noexcept;
        [[nodiscard]] static MatrixTransformation rotationZ(double radians) noexcept;
        [[nodiscard]] static MatrixTransformation shear(const Vector3d &vx, const Vector3d &vy, const Vector3d &vz) noexcept;
        [[nodiscard]] MatrixTransformation operator*(const MatrixTransformation &other) const noexcept;
        [[nodiscard]] MatrixTransformation transposed() const noexcept;
        [[nodiscard]] MatrixTransformation inverse() const noexcept;

        [[nodiscard]] Vector3d transformVector(const Vector3d &vector) const noexcept;
        [[nodiscard]] Point3d transformPoint(const Point3d &point) const noexcept;

        template<typename RayType>
        [[nodiscard]] RayType transformRay(const RayType &ray) const noexcept
        {
            return RayType(
                transformPoint(ray.getOrigin()),
                transformVector(ray.getDirection()));
        }

    private:
        std::array<double, 16> _values;
    };
}

#endif /* !MATRIX_TRANSFORMATION_HPP */
