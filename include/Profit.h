#pragma once

// Clasa care tine evidenta profitului pe parcursul simularii.
// Profitul este actualizat incremental, la fiecare tick sau eveniment.
class Profit {
    int total;                // profitul total
    int deadAgents;           // agenti pierduti
    int latePackages;         // pachete livrate cu intarziere
    int undeliveredPackages;  // pachete nelivrate

public:
    Profit()
        : total(0), deadAgents(0),
          latePackages(0), undeliveredPackages(0) {}

    // Adauga recompensa pentru livrare
    void addReward(int r) { total += r; }

    // Scade costul de operare
    void addCost(int c) { total -= c; }

    // Penalizare pentru agent mort
    void addDeadAgent() {
        total -= 500;
        deadAgents++;
    }

    // Penalizare pentru livrare intarziata
    void addLate() {
        total -= 50;
        latePackages++;
    }

    // Penalizare pentru pachet nelivrat
    void addUndelivered() {
        total -= 200;
        undeliveredPackages++;
    }

    int getTotal() const { return total; }
    int getDeadAgents() const { return deadAgents; }
    int getLate() const { return latePackages; }
    int getUndelivered() const { return undeliveredPackages; }
};
