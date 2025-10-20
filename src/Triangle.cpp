#include "../include/Triangle.h"

Triangle::Triangle() = default;

Triangle::Triangle(Triangle const& other) {
    for (size_t i = 0; i < 3; ++i) {
        this->points[i] = other.points[i];
    }
}

Triangle::Triangle(Triangle&& other) noexcept {
    for (size_t i = 0; i < 3; ++i) {
        this->points[i] = std::move(other.points[i]);
    }
}

Point Triangle::get_center() {
    double x_center = 0.0, y_center = 0.0;

    for (size_t i = 0; i < 3; ++i) {
        x_center += this->points[i].x;
        y_center += this->points[i].y;
    }

    x_center /= 3.0;
    y_center /= 3.0;

    return Point(x_center, y_center);
}

std::istream& Triangle::read_from_stream(std::istream& istream) {
    double x0, y0, l, tet, rot, gam;
    istream >> x0 >> y0 >> l >> tet >> rot;

    if (abs(rot - 1.0) < eps) {
        gam = -60;
    } else {
        gam = 60;
    }

    double x1 = x0 + l * cos(tet * M_PI / 180.0);
    double y1 = y0 + l * sin(tet * M_PI / 180.0);

    double x2 = (x1 - x0) * cos(gam * M_PI / 180.0) - (y1 - y0) * sin(gam * M_PI / 180.0) + x0;
    double y2 = (x1 - x0) * sin(gam * M_PI / 180.0) + (y1 - y0) * cos(gam * M_PI / 180.0) + y0;

    Point p0(x0, y0), p1(x1, y1), p2(x2, y2);

    this->points[0] = p0;
    this->points[1] = p1;
    this->points[2] = p2;

    return istream;
}

std::ostream& Triangle::write_to_stream(std::ostream& ostream) const {
    for (size_t i = 0; i < 3; ++i) {
        ostream << "(" << this->points[i].x << " ; " << this->points[i].y << ")" << std::endl;
    }

    return ostream;
}

Triangle::operator double() const {
    Point p1 = this->points[0], p2 = this->points[1], p3 = this->points[2];

    double area = 0.5 * abs(p1.x * (p2.y - p3.y) + p2.x * (p3.y - p1.y) + p3.x * (p1.y - p2.y));

    return area;
}

bool Triangle::operator==(Triangle const& other) const {
    for (size_t i = 0; i < 3; ++i) {
        if (this->points[i] != other.points[i]) {
            return false;
        }
    }

    return true;
}

Triangle& Triangle::operator=(Triangle const& other) {
    for (size_t i = 0; i < 3; ++i) {
        this->points[i] = other.points[i];
    }

    return *this;
}

Triangle& Triangle::operator=(Triangle&& other) noexcept {
    for (size_t i = 0; i < 3; ++i) {
        this->points[i] = std::move(other.points[i]);
    }

    return *this;
}