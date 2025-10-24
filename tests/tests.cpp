#include <gtest/gtest.h>
#include "../include/figure.h"
#include "../include/array.h"
#include "../include/pentagon.h"
#include "../include/rhomb.h"
#include "../include/trapezoid.h"

// EXPECT_NEAR проверяет в пределе погрешности эпсилон 
const double EPSILON = 1e-9;

TEST(GeometryTest, RhombAreaAndCenter) {
    Rhomb rhomb({0, 0}, {2, 2}, {4, 0}, {2, -2});
    EXPECT_NEAR(8.0, (double)rhomb, EPSILON);
    std::pair<double, double> center = rhomb.geo_center();
    EXPECT_NEAR(2.0, center.first, EPSILON);
    EXPECT_NEAR(0.0, center.second, EPSILON);
}

TEST(GeometryTest, PentagonAreaAndCenter) {
    Pentagon p({0, 0}, {4, 0}, {6, 3}, {2, 5}, {-2, 3});
    EXPECT_NEAR(26.0, (double)p, EPSILON);
    std::pair<double, double>  center = p.geo_center();
    EXPECT_NEAR(2.0, center.first, EPSILON);
    EXPECT_NEAR(2.2, center.second, EPSILON);
}

TEST(GeometryTest, TrapezoidAreaAndCenter) {
    Trapezoid t({0, 0}, {4, 0}, {3, 2}, {1, 2});
    EXPECT_NEAR(6.0, (double)t, EPSILON);
    std::pair<double, double>  center = t.geo_center();
    EXPECT_NEAR(2.0, center.first, EPSILON);
    EXPECT_NEAR(1.0, center.second, EPSILON);
}

 // проверка копирования =
TEST(OperatorTest, CopyAssignment) {
    Pentagon p1({0, 0}, {1, 0}, {2, 1}, {1, 2}, {0, 1});
    Pentagon p2;
    // вызываем оператор 
    p2 = p1; 
    // провкряем что объекты идентичны
    EXPECT_TRUE(p1 == p2);
}

// проверка перемещения =
TEST(OperatorTest, MoveAssignment) {
    Rhomb r1({1, 1}, {3, 3}, {5, 1}, {3, -1});
    // копия r1
    Rhomb r_expected = r1; 
    Rhomb r2;
    // r2 забирает данныве у r1
    r2 = std::move(r1);
    // сравниваем r2 и копию r1
    EXPECT_TRUE(r2 == r_expected);
}

// сравнение ==
TEST(OperatorTest, EqualityOperatorVirtual) {
    Rhomb r1({1, 1}, {2, 2}, {3, 1}, {2, 0});
    Trapezoid t1({1, 1}, {2, 2}, {3, 1}, {2, 0}); 
    Rhomb r2 = r1; // копия ромба 
    const Figure& f_r2 = r2; // для ромба создаем ссылку кот будет рассматривтаь его как объект figure 
    EXPECT_TRUE(r1 == f_r2); // комп-тор должен понтяь что f_r2 это rhomb 
    const Figure& f_t1 = t1; // для трапеции создаем ссылку кот будет рассматривтаь его как объект figure 
    EXPECT_FALSE(r1 == f_t1);
}


TEST(ArrayTest, TotalAreaCalculation) {
    Array arr;
    arr.add(new Rhomb({0, 0}, {1, 1}, {2, 0}, {1, -1}));        
    arr.add(new Pentagon({0, 0}, {1, 0}, {1, 1}, {0, 1}, {0.5, 1.5})); 
    EXPECT_NEAR(2.75, arr.get_all_area(), EPSILON);
}


TEST(ArrayTest, RemoveElementByIndex) {
    Array arr;
    arr.add(new Rhomb({0, 0}, {1, 1}, {2, 0}, {1, -1})); 
    arr.add(new Trapezoid({1, 1}, {5, 1}, {4, 3}, {2, 3}));
    ASSERT_EQ(arr.getSize(), 2);
    arr.remove(0); 
    EXPECT_EQ(arr.getSize(), 1);
    EXPECT_NEAR(6.0, arr.get_all_area(), EPSILON);
    const Trapezoid* t_ptr = dynamic_cast<const Trapezoid*>(arr.getFigure(0));
    ASSERT_NE(nullptr, t_ptr);
}