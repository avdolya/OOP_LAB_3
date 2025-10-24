#include "../include/rhomb.h"
#include <algorithm>

Rhomb::Rhomb(std::pair<double, double> p0, std::pair<double, double> p1, std::pair<double, double> p2, std::pair<double, double> p3) {
    points[0] = p0;
    points[1] = p1;
    points[2] = p2;
    points[3] = p3;
}


Rhomb::Rhomb(const Rhomb& other) {
    for (int i = 0; i < 4; i++) {
        points[i] = other.points[i];
    }
}


std::pair<double, double> Rhomb::geo_center() const {
    double cnt_x = 0;
    double cnt_y = 0;
    for (int i = 0; i < 4; i++) {
        cnt_x += points[i].first;
        cnt_y += points[i].second;   
    }
    return {cnt_x / 4, cnt_y / 4};
    
}


Rhomb::operator double() const {
    double area = 0;
    for (int i = 0; i < 4; i++) {
        int j = (i + 1) % 4;
        area += points[i].first * points[j].second - points[i].second * points[j].first;
    }
    return std::abs(area) / 2.0;
}


Rhomb& Rhomb::operator=(const Rhomb& other) {
    for (int i = 0; i < 4; i++) {
        points[i] = other.points[i];
    }
    return  *this;
}



Rhomb& Rhomb::operator=(Rhomb&& other) noexcept {
    for (int i = 0; i < 4; i++) {
        // std::move преобразует lvalue объекты в rvalue объекты 
        points[i] = std::move(other.points[i]); 
    }
    return  *this;
}


bool Rhomb::operator==(const Rhomb& other) const {
    std::pair<double, double> sorted1[4];  
    std::pair<double, double> sorted2[4];

    std::copy(points, points + 4, sorted1); 
    std::copy(other.points, other.points + 4, sorted2); 

    auto cmp = [](const std::pair<double, double>& a, 
                  const std::pair<double, double>& b) {
        return (a.first < b.first) || 
               (a.first == b.first && a.second < b.second);
    };
    
    std::sort(sorted1, sorted1 + 4, cmp);   
    std::sort(sorted2, sorted2 + 4, cmp);   

    for (int i = 0; i < 4; i++) {
        if (sorted1[i] != sorted2[i]) {
            return false;
        }
    }
    return true;
    }


bool Rhomb::operator==(const Figure& other) const {
    const Rhomb* other_rhomb = dynamic_cast<const Rhomb*>(&other);
    if (other_rhomb == nullptr) {
        return false;
    }
    return *this == *other_rhomb; // разименовываем указатели и сравниваем
    }

void Rhomb::print(std::ostream& os) const {
    for (int i = 0; i < 4; i++) {
        os << points[i].first << " " << points[i].second << " ";
    }
}
void Rhomb::read(std::istream& is) {
    for (int i = 0; i < 4; i++) {
        is >> points[i].first >> points[i].second;
    }
}


