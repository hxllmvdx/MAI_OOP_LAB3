#include "../include/Triangle.h"
#include "../include/SquareAndRectangle.h"
#include <vector>

void print_help() {
    std::cout << "Option 0 - show help.\n";
    std::cout << "Option 1 - add triangle.\n";
    std::cout << "Option 2 - add square or rectandle.\n";
    std::cout << "Option 3 - show figures.\n";
    std::cout << "Option 4 - print total area.\n";
    std::cout << "Option 5 - delete last object.\n";
    std::cout << "Option 6 - clear data.\n";
    std::cout << "Option e - exit.\n";
}

void add_triangle(std::vector<Figure*>& figures) {
    std::cout << "Enter 5 numbers in format x0 y0 l tet rot (where x0, y0 - coordinates, l - side len, tet - rotation angle needed to get first side, rot - rotation of figure (1 for clockwise, 0 for counter)):\n";
    auto fig = new Triangle();
    std::cin >> *fig;
    figures.push_back(fig);
    std::cout << "Figure added successfully.\n";
}

void add_square_or_rectangle(std::vector<Figure*>& figures) {
    std::cout << "Enter 6 numbers in format x0 y0 l w tet rot (where x0, y0 - coordinates, l - length, w - width, tet - rotation angle needed to get first side, rot - rotation of figure (1 for clockwise, 0 for counter)):\n";
    auto fig = new SqAndRec();
    std::cin >> *fig;
    figures.push_back(fig);
    std::cout << "Figure added successfully.\n";
}

void show(std::vector<Figure*> const& figures) {
    if (figures.empty()) {
        std::cout << "Nothing to show.\n";
        return;
    }

    std::cout << "+------------------+\n";
    for (size_t i = 0; i < figures.size(); ++i) {
        std::cout << "Coordinates:\n" << *figures[i];

        Point center = figures[i]->get_center();
        std::cout << "Center: (" << center.x << " ; " << center.y << ")\n";

        double const area = *figures[i];
        std::cout << "Area: " << area << std::endl;
        std::cout << "+------------------+\n";
    }
}

void print_total_area(std::vector<Figure*> const& figures) {
    if (figures.empty()) {
        std::cout << "List of figures is emty.\n";
        return;
    }

    double total_area = 0.0;

    for (size_t i = 0; i < figures.size(); ++i) {
        total_area += *figures[i];
    }

    std::cout << "Total area: " << total_area << std::endl;
}

void delete_last_figure(std::vector<Figure*>& figures) {
    if (figures.empty()) {
        std::cout << "Nothing to delete.\n";
        return;
    }


    auto obj = figures.end() - 1;
    delete *obj;
    figures.erase(obj);

    std::cout << "Successfully deleted.\n";
}

void clear(std::vector<Figure*>& figures) {
    if (figures.empty()) {
        std::cout << "Nothing to clear.\n";
        return;
    }

    for (Figure* fig : figures) {
        delete fig;
    }

    figures.clear();

    std::cout << "Successfully cleared.\n";
}

int main() {
    std::vector<Figure*> figures;
    char option = '0';

    print_help();

    while (true) {
        std::cin >> option;

        switch (option) {
            case '0':
                print_help();
                break;

            case '1':
                add_triangle(figures);
                break;

            case '2':
                add_square_or_rectangle(figures);
                break;

            case '3':
                show(figures);
                break;

            case '4':
                print_total_area(figures);
                break;

            case '5':
                delete_last_figure(figures);
                break;

            case '6':
                clear(figures);
                break;

            case 'e':
                clear(figures);
                std::cout << "Exiting...\n";
                return 0;

            default:
                std::cout << "Invalid option.\n";
                break;
        }
    }
}