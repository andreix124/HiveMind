#include "../include/Selector.h"
#include "../include/Utils.h"
#include <cstring>

// Selectorul decide ce agent primeste un pachet.
// Pentru fiecare agent liber se calculeaza un scor
// si se alege varianta cea mai avantajoasa.
Agent* Selector::pickAgent(int tick,
                           Package& p,
                           Agent** agents,
                           int agentCount,
                           Client* clients,
                           int clientCount) {
    // Pachetul trebuie sa fie disponibil
    if (!p.isWaiting()) return 0;
    if (p.getAgent() != -1) return 0;

    int ci = p.getClient();
    if (ci < 0 || ci >= clientCount) return 0;

    Position dest = clients[ci].getPos();

    Agent* best = 0;
    int bestScore = -1000000;

    for (int i = 0; i < agentCount; i++) {
        Agent* a = agents[i];
        if (!a) continue;

        // Ignoram agentii indisponibili
        if (strcmp(a->getState(), "DEAD") == 0) continue;
        if (a->getPackage() != -1) continue;

        // Estimam timpul pana la client
        Position ap = a->getPos();
        int dist = manhattan(ap.getX(), ap.getY(),
                             dest.getX(), dest.getY());
        int eta = ceilDiv(dist, a->getSpeed());

        // Calcul scor simplu: reward minus cost
        int score = p.getReward() - eta * a->getCost();

        // Penalizare daca pare intarziat
        if (tick + eta > p.getDueTick())
            score -= 200;

        if (score > bestScore) {
            bestScore = score;
            best = a;
        }
    }

    return best;
}
