#ifndef SHAPE_HPP
#define SHAPE_HPP

#include "Constants.hpp"

class Shape {
protected:
    int x;
    int y;
    int z;
    char drawChar;

public:
    Shape(int x, int y, int z, char drawChar);
    virtual ~Shape();

    virtual void draw(char screen[SCREEN_HEIGHT][SCREEN_WIDTH],
                     int zbuffer[SCREEN_HEIGHT][SCREEN_WIDTH]) = 0;

    virtual void move(int dx, int dy);

    int getX() const;
    int getY() const;
    int getZ() const;
    char getDrawChar() const;

    void setPosition(int nx, int ny);
    void setZ(int nz);

    // Dosyaya yazarken / okurken tip bilgisi
    virtual char getTypeId() const = 0;
    virtual void serialize(std::ostream &os) const = 0;

    static Shape* deserialize(std::istream &is);
};

#endif