#ifndef LISTS_HPP
#define LISTS_HPP

#include "Shape.hpp"

struct ShapeNode {
    Shape* data;
    ShapeNode* next;

    ShapeNode(Shape* s);
};

struct MainNode {
    int id;            // sadece takip için
    ShapeNode* shapes; // tek yönlü şekil listesi
    MainNode* prev;
    MainNode* next;

    MainNode(int id);
    ~MainNode();
};

struct MainList {
    MainNode* head;
    MainNode* tail;

    MainList();
    ~MainList();

    bool isEmpty() const;
    MainNode* pushBack(int id);
    void clear();
};

// Yardımcı fonksiyonlar
ShapeNode* addShapeFront(ShapeNode* head, Shape* shape);
ShapeNode* removeShape(ShapeNode* head, ShapeNode* target, bool deleteShape);
int countShapes(ShapeNode* head);

#endif