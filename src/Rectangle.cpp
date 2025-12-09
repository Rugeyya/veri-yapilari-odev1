/**
* @file             Rectangle.cpp
* @description      Dikdörtgen şekil sınıfı.
* @course           2.A
* @assignment       ÖDEV-1.
* @date             04.11.2025
* @author           G231210555 - Rügeyya Bayramova
*/

#include "Rectangle.hpp"
#include <iostream>

Rectangle::Rectangle(int x, int y, int z, char drawChar, int width, int height)
    : Shape(x, y, z, drawChar), width(width), height(height) {
}

Rectangle::~Rectangle() {
}

void Rectangle::draw(char screen[SCREEN_HEIGHT][SCREEN_WIDTH],
                     int zbuffer[SCREEN_HEIGHT][SCREEN_WIDTH]) {
    // x, y -> dikdortgenin sol-ust kosesi
    for (int row = 0; row < height; ++row) {
        int yy = y + row;
        if (yy < 0 || yy >= SCREEN_HEIGHT) continue;

        for (int col = 0; col < width; ++col) {
            int xx = x + col;
            if (xx < 0 || xx >= SCREEN_WIDTH) continue;

            bool border =
                (row == 0) || (row == height - 1) || // ust / alt kenar
                (col == 0) || (col == width  - 1);   // sol / sag kenar

            if (!border) continue; // ici bos, sadece cerceve

            if (z >= zbuffer[yy][xx]) {
                screen[yy][xx]  = drawChar;  // # gibi
                zbuffer[yy][xx] = z;
            }
        }
    }
}


char Rectangle::getTypeId() const {
    return 'R';
}

void Rectangle::serialize(std::ostream &os) const {
    os << getTypeId() << ' ' << x << ' ' << y << ' ' << z << ' ' << drawChar
       << ' ' << width << ' ' << height << '\n';
}

int Rectangle::getWidth() const { return width; }
int Rectangle::getHeight() const { return height; }