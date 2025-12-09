#ifndef TRIANGLE_HPP
#define TRIANGLE_HPP

#include "Shape.hpp"

class Triangle : public Shape {
private:
    int height;

public:
    Triangle(int x, int y, int z, char drawChar, int height);
    virtual ~Triangle();

    virtual void draw(char screen[SCREEN_HEIGHT][SCREEN_WIDTH],
                      int zbuffer[SCREEN_HEIGHT][SCREEN_WIDTH]);

    virtual char getTypeId() const;
    virtual void serialize(std::ostream &os) const;

    int getHeight() const;
};

#endif