/**
* @file             Star.cpp
* @description      Yıldız şekil sınıfı.
* @course           2.A 
* @assignment       ÖDEV-1.
* @date             07.11.2025
* @author           G231210555 - Rügeyya Bayramova
*/

#include "Star.hpp"
#include <ostream>

Star::Star(int x, int y, int z, char drawChar, int radius)
    : Shape(x, y, z, drawChar), radius(radius) {
}

Star::~Star() {
}

void Star::draw(char screen[SCREEN_HEIGHT][SCREEN_WIDTH],
                int zbuffer[SCREEN_HEIGHT][SCREEN_WIDTH]) {
    // x, y -> yildizin merkezi
    int cx = x;
    int cy = y;

    // Merkez nokta
    auto putPixel = [&](int xx, int yy) {
        if (xx < 0 || xx >= SCREEN_WIDTH)  return;
        if (yy < 0 || yy >= SCREEN_HEIGHT) return;
        if (z >= zbuffer[yy][xx]) {
            screen[yy][xx]  = drawChar;  // +
            zbuffer[yy][xx] = z;
        }
    };

    putPixel(cx, cy);

    for (int k = 1; k <= radius; ++k) {
        // Dikey kol
        putPixel(cx,     cy - k);
        putPixel(cx,     cy + k);

        // Yatay kol
        putPixel(cx - k, cy);
        putPixel(cx + k, cy);

        // Caprazlar
        putPixel(cx - k, cy - k);
        putPixel(cx + k, cy - k);
        putPixel(cx - k, cy + k);
        putPixel(cx + k, cy + k);
    }
}


char Star::getTypeId() const {
    return 'S';
}

void Star::serialize(std::ostream &os) const {
    os << getTypeId() << ' ' << x << ' ' << y << ' ' << z << ' ' << drawChar
       << ' ' << radius << ' ' << 0 << '\n';
}

int Star::getRadius() const { return radius; }