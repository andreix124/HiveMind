#include <cstdlib>
#include <ctime>
#include <iostream>

#include "../include/Config.h"
#include "../include/ConfigIO.h"
#include "../include/Error.h"

#include "../include/Map.h"
#include "../include/Sim.h"
#include "../include/Agent.h"

using namespace std;

int main() {
    // Seed pentru rand(), ca sa avem harti/pachete diferite la fiecare rulare
    srand((unsigned)time(0));

    try {
        // Citim configurarea din fisier
        Config cfg;
        if (!ConfigIO::load("simulation_setup.txt", cfg))
            throw Error("Nu pot deschide simulation_setup.txt");

        // 1) Generam map.txt procedural (Strategy Pattern prin MapContext)
        MapContext ctx;
        ProceduralMapGenerator gen;
        gen.setCounts(cfg.clientsCount, cfg.maxStations);
        ctx.setStrategy(&gen);
        ctx.executeGenerate(cfg.width, cfg.height);

        // 2) Incarcam harta din fisierul generat
        Map map;
        if (!map.loadFromFile("map.txt"))
            throw Error("Nu pot incarca map.txt");

        // 3) Verificam ca exista baza (B) si luam coordonatele ei
        int bx = 0, by = 0;
        if (!map.findFirst('B', bx, by))
            throw Error("Nu exista baza 'B' in map.txt");

        // 4) Pornim simularea si adaugam agentii din config
        Sim sim(&map, cfg);

        // Dronele pornesc din baza
        for (int i = 0; i < cfg.drones; i++) {
            Agent* a = new Drone();
            a->setPos(bx, by);
            sim.addAgent(a);
        }

        // Robotii pornesc din baza
        for (int i = 0; i < cfg.robots; i++) {
            Agent* a = new Robot();
            a->setPos(bx, by);
            sim.addAgent(a);
        }

        // Scuterele pornesc din baza
        for (int i = 0; i < cfg.scooters; i++) {
            Agent* a = new Scooter();
            a->setPos(bx, by);
            sim.addAgent(a);
        }

        // Rulam simularea numarul de tick-uri cerut
        sim.run(cfg.maxTicks);
    }
    catch (const Error& e) {
        // Tratam erorile noastre custom (fisier lipsa, harta invalida, etc)
        cout << "EROARE: " << e.what() << "\n";
        return 1;
    }

    return 0;
}
