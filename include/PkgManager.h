#pragma once
#include <cstdlib>
#include "Package.h"

// Manager pentru pachete.
// Se ocupa de generarea pachetelor la intervale regulate.
// Foloseste un vector dinamic.
class PkgManager {
    Package* pkgs;       // lista de pachete
    int count;           // cate pachete exista
    int cap;             // capacitate maxima
    int nextID;          // id pentru urmatorul pachet
    int spawnInterval;   // la cate tick-uri apare un pachet

public:
    PkgManager(int capacity, int interval)
        : pkgs(0), count(0), cap(capacity),
          nextID(0), spawnInterval(interval) {
        pkgs = new Package[cap];
    }

    int getCount() const { return count; }

    // Acces la pachete
    Package& get(int i) { return pkgs[i]; }
    const Package& get(int i) const { return pkgs[i]; }

    // Incearca sa creeze un pachet nou
    void trySpawn(int tick, int clientCount) {
        if (clientCount <= 0) return;
        if (count >= cap) return;
        if (spawnInterval <= 0) return;
        if (tick % spawnInterval != 0) return;

        int reward = 200 + (rand() % 601);   // 200 - 800
        int deadline = 10 + (rand() % 11);  // 10 - 20
        int cIndex = rand() % clientCount;

        pkgs[count].init(nextID++, tick, deadline, reward, cIndex);
        count++;
    }

    ~PkgManager() {
        delete[] pkgs;
    }
};
