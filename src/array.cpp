#include "../include/array.h"
#include "../include/figure.h"
Array::Array() : figures(nullptr), size(0), cap(0) {}

Array::~Array() {
    for (int i = 0; i < size; i++) {      
        delete figures[i];  
    }
    delete[] figures;   
}


void Array::reallocate() {
    int new_cap = (cap == 0) ? 1 : cap * 2;
    Figure** new_figures = new Figure*[new_cap];
    if (figures != nullptr) {
        for (int i = 0; i < size; i++) {
            new_figures[i] = figures[i];
        }
        delete[] figures;
    }
    figures = new_figures;
    cap = new_cap;
}


void Array::add(Figure* figure) {
    if (size >= cap) {
        reallocate();
    }
    figures[size] = figure;
    size++;
}

void Array::remove(int index) {
    if (index < 0 || index >= size) {
        return;  
    }
    delete figures[index];
    for (int i = index; i < size - 1; i++) {
        figures[i] = figures[i + 1];
    }
    size--;
}


Figure* Array::getFigure(int index) const {
    if (index < 0 || index >= size) {
        throw std::out_of_range("out of range");
    }
    return figures[index];
}


int Array::getSize() const {
    return size;
}


int Array::getCapacity() const {
    return cap;
}

double Array::get_all_area() const {
    double sum = 0;
    for (int i = 0; i < size; ++i)
        sum += (double)(*figures[i]);
    return sum;
}

void Array::printFigures() const {
    for (int i = 0; i < size; ++i) {
        std::cout << "Фигура №" << i + 1 << ": ";
        std::cout << *figures[i] << " ";
        auto center = figures[i]->geo_center();
        std::cout << "Center: (" << center.first << ", " << center.second << ") ";
        std::cout << "Area: " << (double)(*figures[i]) << std::endl;
    }

}