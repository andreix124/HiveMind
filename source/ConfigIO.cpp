#include "../include/ConfigIO.h"
#include <fstream>

using namespace std;

bool ConfigIO::load(const char* filename, Config& cfg) {
    ifstream file(filename);
    if (!file.is_open()) return false;

    file >> cfg.width;
    file >> cfg.height;
    file >> cfg.maxTicks;
    file >> cfg.maxStations;
    file >> cfg.clientsCount;
    file >> cfg.drones;
    file >> cfg.robots;
    file >> cfg.scooters;
    file >> cfg.totalPackages;
    file >> cfg.spawnFrequency;

    file.close();
    return true;
}
