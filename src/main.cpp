#include "../include/array.h"
#include "../include/pentagon.h"
#include "../include/rhomb.h"
#include "../include/trapezoid.h"
#include "../include/figure.h"
#include <iostream>

int main() {
    Pentagon  pentagon({0, 0}, {4, 0}, {6, 3}, {2, 5}, {-2, 3});
    Trapezoid trapezoid({0, 0}, {4, 0}, {3, 2}, {1, 2});
    Rhomb rhomb({0, 0}, {2, 2}, {4, 0}, {2, -2});

    std::cout << "Pentagon: " << pentagon << " ";
    std::cout << "Center: (" << pentagon.geo_center().first << ", " << pentagon.geo_center().second << ") ";
    std::cout << "Area: " << (double)pentagon << std::endl;

    std::cout << "Trapezoid: " << trapezoid << " ";
    std::cout << "Center: (" << trapezoid.geo_center().first << ", " << trapezoid.geo_center().second << ") ";
    std::cout << "Area: " << (double)trapezoid << std::endl;

    std::cout << "Rhombus: " << rhomb << " ";
    std::cout << "Center: (" << rhomb.geo_center().first << ", " << rhomb.geo_center().second << ") ";
    std::cout << "Area: " << (double)rhomb << std::endl << std::endl;

    
    Array arr;
    arr.add(new Pentagon(pentagon));
    arr.add(new Trapezoid(trapezoid));
    arr.add(new Rhomb(rhomb));

    arr.printFigures();
    std::cout << "Total area: " << arr.get_all_area() << std::endl;


}

