#include "../include/Figure.h"

std::istream& operator>>(std::istream& istream, Figure& polygon) {
    polygon.read_from_stream(istream);

    return istream;
}

std::ostream& operator<<(std::ostream& ostream, Figure const& polygon) {
    polygon.write_to_stream(ostream);

    return ostream;
}