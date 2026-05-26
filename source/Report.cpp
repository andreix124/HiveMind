#include "../include/Report.h"
#include <fstream>

using namespace std;

void Report::write(const char* filename,
                   int ticks,

                   int packagesTotal,
                   int packagesDelivered,
                   int packagesLate,
                   int packagesUndelivered,

                   int agentsTotal,
                   int agentsDead,
                   int drones,
                   int robots,
                   int scooters,

                   int totalRewards,
                   int totalCosts,
                   int penaltyDead,
                   int penaltyLate,
                   int penaltyUndelivered,
                   int profitFinal) {
    ofstream out(filename);
    if (!out.is_open()) return;

    out << "Ticks: " << ticks << "\n\n";

    out << "Pachete totale: " << packagesTotal << "\n";
    out << "Pachete livrate: " << packagesDelivered << "\n";
    out << "Pachete intarziate: " << packagesLate << "\n";
    out << "Pachete nelivrate: " << packagesUndelivered << "\n\n";

    out << "Agenti totali: " << agentsTotal << "\n";
    out << "Agenti pierduti (DEAD): " << agentsDead << "\n";
    out << "Tipuri de agenti: Drone=" << drones
        << " Roboti=" << robots
        << " Scootere=" << scooters << "\n\n";

    out << "Raport financiar\n";
    out << "Venituri totale: " << totalRewards << "\n";
    out << "Costuri operare: " << totalCosts << "\n";
    out << "Penalizare (Dead): " << penaltyDead << "\n";
    out << "Penalizari de intarziere: " << penaltyLate << "\n";
    out << "Penalizari nelivrare: " << penaltyUndelivered << "\n";
    out << "Profit final/NET: " << profitFinal << "\n";

    out.close();
}
