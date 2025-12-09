/**
* @file            Triangle.cpp
* @description     Üçgen şekil sınıfı.
* @course          2.A
* @assignment      ÖDEV-1.
* @date            07.11.2025
* @author          G231210555 - Rügeyya Bayramova            
*/

#include "Triangle.hpp"
#include <ostream>

Triangle::Triangle(int x, int y, int z, char drawChar, int height)
    : Shape(x, y, z, drawChar), height(height) {
}

Triangle::~Triangle() {
}

void Triangle::draw(char screen[SCREEN_HEIGHT][SCREEN_WIDTH],
                    int zbuffer[SCREEN_HEIGHT][SCREEN_WIDTH]) {
    // x, y -> ucgenin tepe noktasi (ortalanmis)
    int cx = x;
    int cy = y;

    for (int row = 0; row < height; ++row) {
        int yy = cy + row;
        if (yy < 0 || yy >= SCREEN_HEIGHT) continue;

        int left  = cx - row;
        int right = cx + row;

        for (int xx = left; xx <= right; ++xx) {
            if (xx < 0 || xx >= SCREEN_WIDTH) continue;

            if (z >= zbuffer[yy][xx]) {
                screen[yy][xx]   = drawChar;   // ^ veya +
                zbuffer[yy][xx]  = z;
            }
        }
    }
}


char Triangle::getTypeId() const {
    return 'T';
}

void Triangle::serialize(std::ostream &os) const {
    os << getTypeId() << ' ' << x << ' ' << y << ' ' << z << ' ' << drawChar
       << ' ' << height << ' ' << 0 << '\n';
}

int Triangle::getHeight() const { return height; }