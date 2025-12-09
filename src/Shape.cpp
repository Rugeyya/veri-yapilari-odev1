/**
* @file            Shape.cpp
* @description     Soyut Shape sınıfının temel fonksiyonlarını içerir. Ortak hareket ve pozisyon işlemleri yapılır.
* @course          2.A
* @assignment      ÖDEV-1.
* @date            04.11.2025
* @author          G231210555 - Rügeyya Bayramova
*/

#include "Shape.hpp"
#include "Triangle.hpp"
#include "Rectangle.hpp"
#include "Star.hpp"

#include <iostream>

Shape::Shape(int x, int y, int z, char drawChar)
    : x(x), y(y), z(z), drawChar(drawChar) {
}

Shape::~Shape() {
}

void Shape::move(int dx, int dy) {
    x += dx;
    y += dy;
}

int Shape::getX() const { return x; }
int Shape::getY() const { return y; }
int Shape::getZ() const { return z; }
char Shape::getDrawChar() const { return drawChar; }

void Shape::setPosition(int nx, int ny) {
    x = nx;
    y = ny;
}

void Shape::setZ(int nz) {
    z = nz;
}

Shape* Shape::deserialize(std::istream &is) {
    char type;
    if (!(is >> type)) {
        return 0;
    }
    int x, y, z;
    char ch;
    int a, b;
    if (!(is >> x >> y >> z >> ch >> a >> b)) {
        return 0;
    }

    switch (type) {
    case 'T':
        return new Triangle(x, y, z, ch, a);
    case 'R':
        return new Rectangle(x, y, z, ch, a, b);
    case 'S':
        return new Star(x, y, z, ch, a);
    default:
        return 0;
    }
}