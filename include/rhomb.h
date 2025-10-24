#ifndef RHOMB_H
#define RHOMB_H

#include "figure.h"
#include <iostream>
#include <utility>

class Rhomb : public Figure {
    private:
        std::pair<double, double> points[4]; 

    public:
        Rhomb()=default;
        Rhomb(std::pair<double, double> p0, std::pair<double, double> p1, std::pair<double, double> p2, std::pair<double, double> p3);
        Rhomb(const Rhomb& other);
        Rhomb& operator=(const Rhomb& other);
        Rhomb& operator=(Rhomb&& other) noexcept;

        std::pair<double, double> geo_center() const;
        operator double() const;

        bool operator==(const Rhomb& other) const;
        bool operator==(const Figure& other) const;   

        void print(std::ostream& os) const;
        void read(std::istream& is);    
};

#endif