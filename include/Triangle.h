#pragma once

#include "Figure.h"

class Triangle: public Figure {
    private:
        Point points[3];

    public:
        Triangle();
        Triangle(Triangle const& other);
        Triangle(Triangle&& other) noexcept;

    public:
        ~Triangle() override = default;

    public:
        Point get_center() override;
        std::istream& read_from_stream(std::istream& istream) override;
        std::ostream& write_to_stream(std::ostream& ostream) const override;

    public:
        operator double() const override;

    public:
        bool operator==(Triangle const& other) const;
        Triangle& operator=(Triangle const& other);
        Triangle& operator=(Triangle&& other) noexcept;
};