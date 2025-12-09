#ifndef STAR_HPP
#define STAR_HPP

#include "Shape.hpp"

class Star : public Shape {
private:
    int radius;

public:
    Star(int x, int y, int z, char drawChar, int radius);
    virtual ~Star();

    virtual void draw(char screen[SCREEN_HEIGHT][SCREEN_WIDTH],
                      int zbuffer[SCREEN_HEIGHT][SCREEN_WIDTH]);

    virtual char getTypeId() const;
    virtual void serialize(std::ostream &os) const;

    int getRadius() const;
};

#endif