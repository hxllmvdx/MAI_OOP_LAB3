#include "../include/Point.h"

Point::Point(double a, double b) {
    x = a;
    y = b;
}

Point::Point(Point const& other) {
    x = other.x;
    y = other.y;
}

Point::Point(Point&& other) noexcept {
    x = other.x;
    y = other.y;

    other.x = 0.0;
    other.y = 0.0;
}

bool Point::operator==(Point const& other) const {
    if (abs(x - other.x) < eps && abs(x - other.x) < eps) {
        return true;
    }

    return false;
}

Point& Point::operator=(Point const& other) {
    x = other.x;
    y = other.y;

    return *this;
}

Point& Point::operator=(Point&& other) noexcept {
    x = std::move(other.x);
    y = std::move(other.y);

    other.x = 0.0;
    other.y = 0.0;

    return *this;
}