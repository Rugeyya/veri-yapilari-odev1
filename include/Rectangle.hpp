#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP

#include "Shape.hpp"

class Rectangle : public Shape {
private:
    int width;
    int height;

public:
    Rectangle(int x, int y, int z, char drawChar, int width, int height);
    virtual ~Rectangle();

    virtual void draw(char screen[SCREEN_HEIGHT][SCREEN_WIDTH],
                      int zbuffer[SCREEN_HEIGHT][SCREEN_WIDTH]);

    virtual char getTypeId() const;
    virtual void serialize(std::ostream &os) const;

    int getWidth() const;
    int getHeight() const;
};

#endif
