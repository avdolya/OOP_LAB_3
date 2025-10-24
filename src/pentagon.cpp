#include "../include/pentagon.h"
#include <algorithm>

Pentagon::Pentagon(std::pair<double, double> p0, std::pair<double, double> p1, std::pair<double, double> p2, std::pair<double, double> p3, std::pair<double, double> p4) {
    points[0] = p0;
    points[1] = p1;
    points[2] = p2;
    points[3] = p3;
    points[4] = p4;
}

Pentagon::Pentagon(const Pentagon& other) {
    for (int i = 0; i < 5; i++) {
        points[i] = other.points[i];
    }
}

std::pair<double, double> Pentagon::geo_center() const {
    double cnt_x = 0;
    double cnt_y = 0;
    for (int i = 0; i < 5; i++) {
        cnt_x += points[i].first;
        cnt_y += points[i].second;   
    }
    return {cnt_x / 5, cnt_y / 5};
}


Pentagon::operator double() const {
    double area = 0;
    for (int i = 0; i < 5; i++) {
        int j = (i + 1) % 5;
        area += points[i].first * points[j].second - points[i].second * points[j].first;
    }
    return std::abs(area) / 2.0;
}

Pentagon& Pentagon::operator=(const Pentagon& other) {
    for (int i = 0; i < 5; i++) {
        points[i] = other.points[i];
    }
    return  *this;
}


Pentagon& Pentagon::operator=(Pentagon&& other) noexcept {
    for (int i = 0; i < 5; i++) {
        // std::move преобразует lvalue объекты в rvalue объекты 
        points[i] = std::move(other.points[i]); 
    }
    return  *this;
}


bool Pentagon::operator==(const Pentagon& other) const {
    std::pair<double, double> sorted1[5];  
    std::pair<double, double> sorted2[5];

    std::copy(points, points + 5, sorted1); 
    std::copy(other.points, other.points + 5, sorted2); 

    auto cmp = [](const std::pair<double, double>& a, 
                  const std::pair<double, double>& b) {
        return (a.first < b.first) || 
               (a.first == b.first && a.second < b.second);
    };
    
    std::sort(sorted1, sorted1 + 5, cmp);   
    std::sort(sorted2, sorted2 + 5, cmp);   

    for (int i = 0; i < 5; i++) {
        if (sorted1[i] != sorted2[i]) {
            return false;
        }
    }
    return true;
}

bool Pentagon::operator==(const Figure& other) const {
    // отличие dynamic_cast static_cast
    // d_c - приводим к типу pentagon с проверкой точно ли объект типа pentaogn 
    // s_c - то же самое только без проверки 
    const Pentagon* other_pentagon = dynamic_cast<const Pentagon*>(&other);
    if (other_pentagon == nullptr) {
        return false;
    }
    return *this == *other_pentagon; // разименовываем указатели и сравниваем
}


void Pentagon::print(std::ostream& os) const {
    for (int i = 0; i < 5; i++) {
        os << points[i].first << " " << points[i].second << " ";
    }
}
void Pentagon::read(std::istream& is) {
    for (int i = 0; i < 5; i++) {
        is >> points[i].first >> points[i].second;
    }
}