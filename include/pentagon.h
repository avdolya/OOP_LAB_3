#ifndef PENTAGON_H
#define PENTAGON_H

#include "figure.h"
#include <iostream>
#include <utility>

class Pentagon : public Figure {
    private:
        std::pair<double, double> points[5]; 

    public:
        Pentagon();
        Pentagon(std::pair<double, double> p0, std::pair<double, double> p1, std::pair<double, double> p2, std::pair<double, double> p3, std::pair<double, double> p4);
        std::pair<double, double> geo_center() const;
        operator double() const;
        // копирование
        Pentagon& operator=(const Pentagon& other);
        // перемещение && - временный объект noexpect - не вызывать исключение
        Pentagon& operator=(Pentagon&& other) noexcept;
        bool operator==(const Pentagon& other) const;
        bool operator==(const Figure& other) const;
        
        
};

#endif