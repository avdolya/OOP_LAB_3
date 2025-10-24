#ifndef TRAPEZOID_H
#define TRAPEZOID_H

#include "figure.h"
#include <iostream>
#include <utility>

class Trapezoid : public Figure {
    private:
        std::pair<double, double> points[4]; 

    public:
        Trapezoid()=default;
        Trapezoid(std::pair<double, double> p0, std::pair<double, double> p1, std::pair<double, double> p2, std::pair<double, double> p3);
        Trapezoid(const Trapezoid& other);
        std::pair<double, double> geo_center() const;
        operator double() const;
 
        Trapezoid& operator=(const Trapezoid& other);
        Trapezoid& operator=(Trapezoid&& other) noexcept;
        bool operator==(const Trapezoid& other) const;
        bool operator==(const Figure& other) const;
           
        void print(std::ostream& os) const;
        void read(std::istream& is); 
};
#endif