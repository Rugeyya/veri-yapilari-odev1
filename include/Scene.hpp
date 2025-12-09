#ifndef SCENE_HPP
#define SCENE_HPP

#include "Lists.hpp"

class Scene {
private:
    MainList mainList;
    MainNode* currentMain;
    ShapeNode* currentShape;

    enum Mode {
        MODE_MAIN,
        MODE_SHAPES
    };
    Mode mode;

    void drawInternal(char screen[SCREEN_HEIGHT][SCREEN_WIDTH],
                      int zbuffer[SCREEN_HEIGHT][SCREEN_WIDTH]);

    MainNode* getNodeAt(int index);
    void deleteCurrentMain();

public:
    Scene();
    ~Scene();

    void generateRandom();
    bool loadFromFile(const char* filename);
    bool saveToFile(const char* filename) const;

    void draw();
    void loop();

    void nextMain();
    void previousMain();
    void nextShape();
    void previousShape();
    void moveCurrentShape(int dx, int dy);
    void deleteCurrentShape();
};

#endif