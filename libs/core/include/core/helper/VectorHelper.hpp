/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** VectorHelper
*/
#ifndef RAYTRACER_VECTORHELPER_HPP
    #define RAYTRACER_VECTORHELPER_HPP

#include "math/MathUtil.hpp"
    #include "math/Vector3X.hpp"

namespace helper {

    class VectorHelper {
    public:
        VectorHelper() = delete;
        ~VectorHelper() = default;

        static inline uint32_t xorshift() noexcept
        {
            uint32_t x = rngState;
            x ^= x << 13;
            x ^= x >> 17;
            x ^= x << 5;
            rngState = x;
            return x;
        }

        static inline double random01() noexcept
        {
            return (xorshift() & 0x00FFFFFF) / 16777216.0;
        }

        static inline double randomDouble(double min, double max) noexcept
        {
            return min + (max - min) * random01();
        }

        static inline math::Vector3d randomInUnitSphere() noexcept
        {
            while (true) {
                math::Vector3d p(
                    randomDouble(-1.0, 1.0),
                    randomDouble(-1.0, 1.0),
                    randomDouble(-1.0, 1.0)
                );

                if (p.dot(p) < 1.0)
                    return p;
            }
        }

        static inline math::Vector3d randomUnitVector() noexcept
        {
            return math::Vector3dUtil::normalized(randomInUnitSphere());
        }

        static inline math::Vector3d randomInHemisphere(const math::Vector3d &normal) noexcept
        {
            math::Vector3d v = randomInUnitSphere();
            return (v.dot(normal) > 0) ? v : -v;
        }

        static inline math::Vector3d randomCosineHemisphere(const math::Vector3d &N) noexcept
        {
            double r1 = random01();
            double r2 = random01();

            double phi = 2.0 * math::PI * r1;
            double cosTheta = std::sqrt(1.0 - r2);
            double sinTheta = std::sqrt(r2);

            math::Vector3d local(
                std::cos(phi) * sinTheta,
                std::sin(phi) * sinTheta,
                cosTheta
            );

            math::Vector3d T;
            if (std::fabs(N.getX()) > 0.1)
                T = math::Vector3dUtil::normalized(math::Vector3d(0, 1, 0).cross(N));
            else
                T = math::Vector3dUtil::normalized(math::Vector3d(1, 0, 0).cross(N));

            math::Vector3d B = N.cross(T);

            return math::Vector3dUtil::normalized(
                T * local.getX() +
                B * local.getY() +
                N * local.getZ()
            );
        }

    private:
        static inline uint32_t rngState = 0x12345678;

    };

}

#endif //RAYTRACER_VECTORHELPER_HPP