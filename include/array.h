#ifndef ARRAY_H
#define ARRAY_H
#include "figure.h"


class Array {
    private:
        Figure** figures;
        int size;
        int cap;


    public:
        Array(); 
        ~Array(); 
        void reallocate();    
        void add(Figure* figure);  
        void remove(int index); 
        Figure* getFigure(int index) const;  
        int getSize() const;  
        int getCapacity() const;
        double get_all_area() const;
        void printFigures() const;


};

#endif