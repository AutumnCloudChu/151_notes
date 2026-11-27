#include "circle.h"
static const float PI = 3.1415926535;

void Circle::move(float dx, float dy){
    x += dx;
    y += dy;
}

void Circle::zoom(float scale){
    r *= scale;
}

float Circle::area(){
    return PI * r * r;
}

Circle::~Circle(){}

Circle::Circle(void){
    x = y = 0.0;
    r = 1.0;
}

Circle::Circle(float radius){
    x = y = 0.0;
    r = radius;
}
