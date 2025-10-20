#pragma once

#include <algorithm>

inline constexpr double eps = 1e-6;

class Point {
    public:
        double x;
        double y;

    public:
        Point(double a = 0.0, double b = 0.0);
        Point(Point const& other);
        Point(Point&& other) noexcept;

    public:
        bool operator==(Point const& other) const;
        Point& operator=(Point const& other);
        Point& operator=(Point&& other) noexcept;
};