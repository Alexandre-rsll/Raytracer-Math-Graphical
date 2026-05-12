/*
** EPITECH PROJECT, 2026
** bsOpenCL
** File description:
** Interval
*/

#ifndef INTERVAL_HPP
    #define INTERVAL_HPP

    #include "math/MathUtil.hpp"

namespace math {

    class Interval {
    public:
        explicit Interval() noexcept : _min(-INFINITE), _max(INFINITE) {}
        explicit Interval(const double min, const double max) noexcept : _min(min), _max(max) {}

        [[nodiscard]] double getMin() const noexcept { return _min; }
        [[nodiscard]] double getMax() const noexcept { return _max; }

        void setMin(const double min) noexcept { _min = min; }
        void setMax(const double max) noexcept { _max = max; }

        [[nodiscard]] double size() const { return  _max - _min; }

        [[nodiscard]] bool contains(const double x) const { return _min <= x && x <= _max; }
        [[nodiscard]] bool surrounds(const double x) const { return _min < x && x < _max; }

        static const Interval EMPTY;
        static const Interval UNIVERSE;

    private:
        double _min;
        double _max;
    };
}

#endif //INTERVAL_HPP
