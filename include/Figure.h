#pragma once

#include "Point.h"
#include <cmath>
#include <iostream>

class Figure {
    public:
        virtual ~Figure() noexcept = default;

    public:
        virtual Point get_center() = 0;
        virtual std::istream& read_from_stream(std::istream& istream) = 0;
        virtual std::ostream& write_to_stream(std::ostream& ostream) const = 0;

    public:
        virtual operator double() const = 0;

    public:
        friend std::istream& operator>>(std::istream& istream, Figure& polygon);
        friend std::ostream& operator<<(std::ostream& ostream, Figure const& polygon);
};