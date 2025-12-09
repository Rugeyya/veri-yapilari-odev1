/**
* @file          Scene.cpp
* @description   Tüm sahneyi yöneten sınıf. Ana liste, şekil listeleri ve çizim ekranını 100x25 karakter dizisiyle oluşturur.
* @course        2.A
* @assignment    ÖDEV-1.
* @date          15.11.2025
* @author        G231210555 - Rügeyya Bayramova
*/

#include "Scene.hpp"
#include "Triangle.hpp"
#include "Rectangle.hpp"
#include "Star.hpp"

#include <iostream>
#include <fstream>
#include <cstdlib>
#include <ctime>

Scene::Scene()
    : currentMain(0), currentShape(0), mode(MODE_MAIN) {
}

Scene::~Scene() {
}

static int randomInRange(int min, int max) {
    return min + std::rand() % (max - min + 1);
}

// ------------------------------------------------------------------
// RASTGELE SAHNE OLUSTURMA
// Her ana dugum icinde 2–7 arasi Triangle/Rectangle/Star karisik
// ------------------------------------------------------------------
void Scene::generateRandom() {
    std::srand(static_cast<unsigned int>(std::time(0)));

    mainList.clear();

    const int MAIN_COUNT = 20; // ana dugum sayisi

    for (int i = 0; i < MAIN_COUNT; ++i) {
        MainNode* node = mainList.pushBack(i);

        int shapeCount = randomInRange(2, 7);

        for (int s = 0; s < shapeCount; ++s) {
            int type = randomInRange(0, 2); // 0=T,1=R,2=S
            int z = randomInRange(0, 9);
            int x = 0;
            int y = 0;
            char ch = '*';
            Shape* shape = 0;

            if (type == 0) {
              // TRIANGLE
                 int height = randomInRange(3, 7);

                // ucgen genislerken saga ve sola dogru "height-1" kadar aciliyor
                 int maxRadius = height - 1;

               // ucgenin merkez x'i: sag/sola tasmayacak sekilde
                 int cx = randomInRange(maxRadius + 10, SCREEN_WIDTH - 1 - maxRadius);

               // ucgenin tepe y'si: asagiya dogru height satir inecek, disari tasmasin
                 int cy = randomInRange(0, SCREEN_HEIGHT - height - 1);

                // Shape'in x,y'sini merkeze/tepeye ayarla
                  x = cx;
                  y = cy;

                  ch = '^';
                  shape = new Triangle(x, y, z, ch, height);
        
            } 
            else if (type == 1) {
                // RECTANGLE
                int width  = randomInRange(4, 12);
                int height = randomInRange(2, 6);

                if (width  > SCREEN_WIDTH)  width  = SCREEN_WIDTH;
                if (height > SCREEN_HEIGHT) height = SCREEN_HEIGHT;

                x = randomInRange(10, SCREEN_WIDTH  - width  - 1);
                y = randomInRange(0, SCREEN_HEIGHT - height - 1);

                ch = '#';
                shape = new Rectangle(x, y, z, ch, width, height);
            } else {
                // STAR
                int radius = randomInRange(1, 5);

                x = randomInRange(radius + 10, SCREEN_WIDTH  - 1 - radius);
                y = randomInRange(radius, SCREEN_HEIGHT - 1 - radius);

                ch = '+';
                shape = new Star(x, y, z, ch, radius);
            }

            if (shape != 0) {
                node->shapes = addShapeFront(node->shapes, shape);
            }
        }
    }

    currentMain  = mainList.head;
    currentShape = (currentMain != 0) ? currentMain->shapes : 0;
    mode = MODE_MAIN;
}

// ------------------------------------------------------------------
// DOSYADAN OKUMA / DOSYAYA YAZMA
// ------------------------------------------------------------------
bool Scene::loadFromFile(const char* filename) {
    std::ifstream in(filename);
    if (!in.is_open()) {
        return false;
    }

    mainList.clear();

    int mainCount = 0;
    if (!(in >> mainCount)) {
        return false;
    }

    for (int i = 0; i < mainCount; ++i) {
        int shapeCount = 0;
        if (!(in >> shapeCount)) {
            return false;
        }
        MainNode* node = mainList.pushBack(i);
        for (int s = 0; s < shapeCount; ++s) {
            Shape* shape = Shape::deserialize(in);
            if (shape != 0) {
                node->shapes = addShapeFront(node->shapes, shape);
            }
        }
    }

    currentMain  = mainList.head;
    currentShape = (currentMain != 0) ? currentMain->shapes : 0;
    mode = MODE_MAIN;
    return true;
}

bool Scene::saveToFile(const char* filename) const {
    std::ofstream out(filename);
    if (!out.is_open()) {
        return false;
    }

    int mainCount = 0;
    MainNode* m = mainList.head;
    while (m != 0) {
        ++mainCount;
        m = m->next;
    }

    out << mainCount << '\n';

    m = mainList.head;
    while (m != 0) {
        int shapeCount = countShapes(m->shapes);
        out << shapeCount << '\n';
        ShapeNode* s = m->shapes;
        while (s != 0) {
            if (s->data != 0) {
                s->data->serialize(out);
            }
            s = s->next;
        }
        m = m->next;
    }

    return true;
}

// ------------------------------------------------------------------
// EKRANA CIZME
// drawInternal: tum sekilleri z-onceligine gore ekrana yazar
// ------------------------------------------------------------------
void Scene::drawInternal(char screen[SCREEN_HEIGHT][SCREEN_WIDTH],
                         int zbuffer[SCREEN_HEIGHT][SCREEN_WIDTH]) {
    // Ekrani temizle
    for (int y = 0; y < SCREEN_HEIGHT; ++y) {
        for (int x = 0; x < SCREEN_WIDTH; ++x) {
            screen[y][x] = ' ';
            zbuffer[y][x] = -1000000;
        }
    }

    // Hic ana dugum yoksa hicbir sey cizme
    if (currentMain == 0) {
        return;
    }

    // SADECE secili ana dugumdeki sekilleri ciz
    ShapeNode* s = currentMain->shapes;
    while (s != 0) {
        if (s->data != 0) {
            s->data->draw(screen, zbuffer);
        }
        s = s->next;
    }
}


// index'teki ana dugumu bulmak icin yardimci fonksiyon
MainNode* Scene::getNodeAt(int index) {
    MainNode* m = mainList.head;
    int i = 0;
    while (m != 0 && i < index) {
        m = m->next;
        ++i;
    }
    return m;
}

// Secili ana dugumu sil
void Scene::deleteCurrentMain() {
    if (currentMain == 0) return;

    MainNode* toDelete = currentMain;
    MainNode* next = (toDelete->next != 0) ? toDelete->next : toDelete->prev;

     // baglantilari kopar
    if (toDelete->prev != 0) {
        toDelete->prev->next = toDelete->next;
    } else {
        mainList.head = toDelete->next;
    }
    if (toDelete->next != 0) {
        toDelete->next->prev = toDelete->prev;
    } else {
        mainList.tail = toDelete->prev;
    }

    delete toDelete;

    currentMain = next;
    currentShape = (currentMain != 0) ? currentMain->shapes : 0;

    if (currentMain == 0) {
        mode = MODE_MAIN;  // hic dugum kalmadi
    }
}

// ------------------------------------------------------------------
// Kullaniciya gorunen cizim
// Solda listeler, sagda sekiller
// ------------------------------------------------------------------
void Scene::draw() {
    char screen[SCREEN_HEIGHT][SCREEN_WIDTH];
    int zbuffer[SCREEN_HEIGHT][SCREEN_WIDTH];
    drawInternal(screen, zbuffer);

    // kac ana dugum var, hangisi aktif?
    int mainCount = 0;
    int currentIndex = -1;
    MainNode* m = mainList.head;
    while (m != 0) {
        if (m == currentMain) currentIndex = mainCount;
        ++mainCount;
        m = m->next;
    }

    for (int y = 0; y < SCREEN_HEIGHT; ++y) {
        int nodeIndex = y;   // her dugum icin 1 satir

        // SOL TARAFTAKI LISTE KISMI (20 dugum sigar)
        if (nodeIndex < mainCount) {
            MainNode* node = getNodeAt(nodeIndex);
            int cnt = countShapes(node->shapes);   // o dugumdeki sekil sayisi

            // ornek:  ***** 3 * <--
            std::cout << "**** " << cnt << " *";
            if (nodeIndex == currentIndex) {
                std::cout << " <--";
            }
        }

        std::cout << "\t";

        // SAGDA SEKILLER
        for (int x = 0; x < SCREEN_WIDTH; ++x) {
            std::cout << screen[y][x];
        }
        std::cout << '\n';
    }
}


// ------------------------------------------------------------------
// Liste gezerken kullanilan fonksiyonlar
// ------------------------------------------------------------------
void Scene::nextMain() {
    if (currentMain != 0 && currentMain->next != 0) {
        currentMain = currentMain->next;
        currentShape = currentMain->shapes;
    }
}

void Scene::previousMain() {
    if (currentMain != 0 && currentMain->prev != 0) {
        currentMain = currentMain->prev;
        currentShape = currentMain->shapes;
    }
}

void Scene::nextShape() {
    if (currentMain == 0) return;
    if (currentShape != 0 && currentShape->next != 0) {
        currentShape = currentShape->next;
    }
}

void Scene::previousShape() {
    if (currentMain == 0 || currentMain->shapes == 0 || currentShape == currentMain->shapes) {
        return;
    }
    ShapeNode* prev = currentMain->shapes;
    while (prev != 0 && prev->next != currentShape) {
        prev = prev->next;
    }
    if (prev != 0) {
        currentShape = prev;
    }
}

void Scene::moveCurrentShape(int dx, int dy) {
    if (currentShape == 0 || currentShape->data == 0) return;
    Shape* sh = currentShape->data;
    int nx = sh->getX() + dx;
    int ny = sh->getY() + dy;
    if (nx < 0) nx = 0;
    if (ny < 0) ny = 0;
    if (nx >= SCREEN_WIDTH)  nx = SCREEN_WIDTH  - 1;
    if (ny >= SCREEN_HEIGHT) ny = SCREEN_HEIGHT - 1;
    sh->setPosition(nx, ny);
}

void Scene::deleteCurrentShape() {
    if (currentMain == 0 || currentShape == 0) return;

    ShapeNode* head = currentMain->shapes;
    ShapeNode* toDelete = currentShape;
    ShapeNode* next = currentShape->next;

    head = removeShape(head, toDelete, true);
    currentMain->shapes = head;

    if (currentMain->shapes == 0) {
        // bu dugumde hic sekil kalmadi, dugumu de sil
        deleteCurrentMain();
        mode = MODE_MAIN;
        return;
    }

    currentShape = (next != 0) ? next : currentMain->shapes;
}

// ------------------------------------------------------------------
// ANA DONGU – modlar arasi gecis
// ------------------------------------------------------------------
void Scene::loop() {
    bool quit = false;
    while (!quit) {
#ifdef _WIN32
        std::system("cls");
#else
        std::system("clear");
#endif
        draw();

        if (mode == MODE_MAIN) {
            std::cout << "\n(ws) hareket  (f) listeyi sec  (c) sil  (q) cikis : ";
        } else {
            std::cout << "\n(awsd) hareket  (q) onceki sekil  (e) sonraki sekil  (c) sekil sil  (g) listeye don  : ";
        }

        char cmd;
        std::cin >> cmd;

        if (mode == MODE_MAIN) {
            switch (cmd) {
            case 'w': previousMain(); break;
            case 's': nextMain();     break;
            case 'f':
                if (currentMain != 0 && currentMain->shapes != 0) {
                    mode = MODE_SHAPES;
                    currentShape = currentMain->shapes;
                }
                break;
            case 'c':
                deleteCurrentMain();
                break;
            case 'q':
                quit = true;
                break;
            default:
                break;
            }
        } else { // MODE_SHAPES
            switch (cmd) {
            case 'a': moveCurrentShape(-1, 0); break;
            case 'd': moveCurrentShape(1, 0);  break;
            case 'w': moveCurrentShape(0, -1); break;
            case 's': moveCurrentShape(0, 1);  break;
            case 'q': previousShape();         break;
            case 'e': nextShape();             break;
            case 'c': deleteCurrentShape();    break;
            case 'g':
                mode = MODE_MAIN;
                currentShape = 0;
                break;
            case 'x':
                // ekstra bir sey istersek
                break;
            case 'Q':
                quit = true;
                break;
            default:
                break;
            }
        }
    }
}
