#ifndef FIGURE_H
#define FIGURE_H


#include <iostream>
#include <utility>

class Figure {

    
    public:
        Figure();
        virtual std::pair<double, double> geo_center() const;
        virtual operator double() const;
        virtual ~Figure();
        // friend не ялвятеся методом имеют доступ к private protected 
        friend std::ostream& operator<<(std::ostream& os, const Figure& figure);
        friend std::istream& operator>>(std::istream& is, Figure& figure);
        
};

#endif