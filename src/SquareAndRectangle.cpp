#include "../include/SquareAndRectangle.h"

SqAndRec::SqAndRec() = default;

SqAndRec::SqAndRec(SqAndRec const& other) {
    for (size_t i = 0; i < 2; ++i) {
        this->points[i] = other.points[i];
    }
}

SqAndRec::SqAndRec(SqAndRec &&other) noexcept {
    for (size_t i = 0; i < 2; ++i) {
        this->points[i] = std::move(other.points[i]);
    }
}

Point SqAndRec::get_center() {
    double x_center = 0.0, y_center = 0.0;

    for (size_t i = 0; i < 2; ++i) {
        x_center += this->points[i].x;
        y_center += this->points[i].y;
    }

    return Point(x_center / 2.0, y_center / 2.0);
}

std::istream& SqAndRec::read_from_stream(std::istream &istream) {
    double x0, y0, l, h, tet, rot, gam;
    istream >> x0 >> y0 >> l >> h >> tet >> rot;

    if (abs(rot - 1.0) < eps) {
        gam = -90;
    } else {
        gam = 90;
    }

    double x1 = x0 + h * cos(tet * M_PI / 180.0);
    double y1 = y0 + h * sin(tet * M_PI / 180.0);

    double x2 = x0 + l * cos((tet + gam) * M_PI / 180);
    double y2 = x0 + l * sin((tet + gam) * M_PI / 180);

    double x3 = x1 + x2 - x0;
    double y3 = y1 + y2 - y0;

    Point p0(x0, y0), p3(x3, y3);

    this->points[0] = p0;
    this->points[1] = p3;

    return istream;
}

std::ostream& SqAndRec::write_to_stream(std::ostream &ostream) const {
    for (size_t i = 0; i < 2; ++i) {
        ostream << "(" << points[i].x << " ; " << points[i].y << ")" << std::endl;
    }

    return ostream;
}

SqAndRec::operator double() const {
    Point p1 = this->points[0], p2 = this->points[1];

    return abs(p1.x - p2.x) * abs(p1.y - p2.y);
}

bool SqAndRec::operator==(const SqAndRec& other) const {
    for (size_t i = 0; i < 2; i++) {
        if (this->points[i] != other.points[i]) {
            return false;
        }
    }

    return true;
}

SqAndRec& SqAndRec::operator=(SqAndRec const& other) {
    for (size_t i = 0; i < 2; ++i) {
        this->points[i] = other.points[i];
    }

    return *this;
}

SqAndRec& SqAndRec::operator=(SqAndRec&& other) noexcept {
    for (size_t i = 0; i < 2; ++i) {
        this->points[i] = std::move(other.points[i]);
    }

    return *this;
}