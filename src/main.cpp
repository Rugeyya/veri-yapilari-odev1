/**
* @file          main.cpp
* @description   Programın giriş noktası. Rastgele sahne oluşturma, dosyadan yükleme ve program döngüsünü başlatma burada.
* @course        2.A
* @assignment    ÖDEV-1.
* @date          18.11.2025
* @author        G231210555 - Rügeyya Bayramova
*/

#include "Scene.hpp"
#include <iostream>
using namespace std;

int main() {
    Scene scene;

    cout << "1) Rastgele olustur" << endl;
    cout << "2) Dosyadan oku" << endl;
    cout << "Seciminiz: ";

    int secim = 0;
    cin >> secim;

    if (secim == 2) {
        char filename[256] = "scene.txt";
        cout << "Dosya adi (varsayilan scene.txt): ";
        cin >> filename;
        if (!scene.loadFromFile(filename)) {
            cout << "Dosya yuklenemedi, rastgele olusturuluyor..." << endl;
            scene.generateRandom();
        }
    } else {
        scene.generateRandom();
    }

    scene.loop();

    if (!scene.saveToFile("scene.txt")) {
        cout << "Kayit sirasinda hata olustu!" << endl;
    }

    return 0;
}
