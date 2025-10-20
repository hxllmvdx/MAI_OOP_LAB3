#pragma once

#include <Figure.h>

class SqAndRec: public Figure {
    private:
        Point points[2];

    public:
        SqAndRec();
        SqAndRec(SqAndRec const& other);
        SqAndRec(SqAndRec&& other) noexcept;

    public:
        ~SqAndRec() override = default;

    public:
        Point get_center() override;
        std::istream& read_from_stream(std::istream &istream) override;
        std::ostream& write_to_stream(std::ostream &ostream) const override;

    public:
        operator double() const override;

    public:
        bool operator==(SqAndRec const& other) const;
        SqAndRec& operator=(SqAndRec const& other);
        SqAndRec& operator=(SqAndRec&& other) noexcept;
};