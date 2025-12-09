/**
* @file            Lists.cpp
* @description     Ana iki yönlü bağlı liste ve şekiller için tek yönlü bağlı liste işlemlerini gerçekleştirir.
* @course          2.A 
* @assignment      ÖDEV-1.
* @date            10.11.2025
* @author          G231210555 - Rügeyya Bayramova 
*/

#include "Lists.hpp"


ShapeNode::ShapeNode(Shape* s)
    : data(s), next(0) {
}

MainNode::MainNode(int id)
    : id(id), shapes(0), prev(0), next(0) {
}

MainNode::~MainNode() {
    ShapeNode* cur = shapes;
    while (cur != 0) {
        ShapeNode* tmp = cur->next;
        delete cur->data;
        delete cur;
        cur = tmp;
    }
}

MainList::MainList() : head(0), tail(0) {
}

MainList::~MainList() {
    clear();
}

bool MainList::isEmpty() const {
    return head == 0;
}

MainNode* MainList::pushBack(int id) {
    MainNode* node = new MainNode(id);
    if (tail == 0) {
        head = tail = node;
    } else {
        tail->next = node;
        node->prev = tail;
        tail = node;
    }
    return node;
}

void MainList::clear() {
    MainNode* cur = head;
    while (cur != 0) {
        MainNode* tmp = cur->next;
        delete cur;
        cur = tmp;
    }
    head = tail = 0;
}

ShapeNode* addShapeFront(ShapeNode* head, Shape* shape) {
    ShapeNode* node = new ShapeNode(shape);
    node->next = head;
    return node;
}

ShapeNode* removeShape(ShapeNode* head, ShapeNode* target, bool deleteShape) {
    if (target == 0 || head == 0) return head;

    if (head == target) {
        ShapeNode* newHead = head->next;
        if (deleteShape) {
            delete head->data;
        }
        delete head;
        return newHead;
    }

    ShapeNode* prev = head;
    ShapeNode* cur = head->next;
    while (cur != 0) {
        if (cur == target) {
            prev->next = cur->next;
            if (deleteShape) {
                delete cur->data;
            }
            delete cur;
            break;
        }
        prev = cur;
        cur = cur->next;
    }
    return head;
}

int countShapes(ShapeNode* head) {
    int c = 0;
    ShapeNode* cur = head;
    while (cur != 0) {
        ++c;
        cur = cur->next;
    }
    return c;
}
