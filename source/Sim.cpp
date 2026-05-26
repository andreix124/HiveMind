#include "../include/Sim.h"

// Initializeaza campurile principale si porneste modulele auxiliare
Sim::Sim(Map* m, const Config& c)
    : map(m), config(c),
      agents(0), agentCount(0), agentCap(8),
      clients(0), clientCount(0),
      baseX(0), baseY(0),
      chargers(0), chargerCount(0),
      pkgManager(0), bfs(0),
      totalRewards(0), totalCosts(0) {

    agents = new Agent*[agentCap];
    for (int i = 0; i < agentCap; i++) agents[i] = 0;

    initClients();
    initChargers();

    pkgManager = new PkgManager(config.totalPackages, config.spawnFrequency);
    bfs = new BFS(map);
}

// Mareste vectorul de agenti cand nu mai e loc
void Sim::ensureAgentCapacity() {
    if (agentCount < agentCap) return;

    int newCap = agentCap * 2;
    Agent** newArr = new Agent*[newCap];
    for (int i = 0; i < newCap; i++) newArr[i] = 0;
    for (int i = 0; i < agentCap; i++) newArr[i] = agents[i];

    delete[] agents;
    agents = newArr;
    agentCap = newCap;
}

// Adauga un agent nou si ii seteaza starea initiala
void Sim::addAgent(Agent* a) {
    ensureAgentCapacity();

    a->setId(agentCount);
    a->setBattery(a->getBatteryMax());
    a->setState("IDLE");
    a->setDeadCounted(0);
    a->setPackage(-1);
    a->clearTarget();
    a->clearPath();
    a->setPos(baseX, baseY);

    agents[agentCount++] = a;
}

// Citeste clientii din harta ('D') si ii pune intr-un vector
void Sim::initClients() {
    clientCount = 0;
    for (int y = 0; y < map->getHeight(); y++)
        for (int x = 0; x < map->getWidth(); x++)
            if (map->get(x, y) == 'D') clientCount++;

    clients = (clientCount > 0) ? new Client[clientCount] : 0;

    int k = 0;
    for (int y = 0; y < map->getHeight(); y++)
        for (int x = 0; x < map->getWidth(); x++)
            if (map->get(x, y) == 'D') {
                clients[k] = Client(k, x, y);
                k++;
            }
}

// Pregateste lista de statii de incarcare (B + toate S)
void Sim::initChargers() {
    if (!map->findFirst('B', baseX, baseY)) { baseX = 0; baseY = 0; }

    chargerCount = 1;
    for (int y = 0; y < map->getHeight(); y++)
        for (int x = 0; x < map->getWidth(); x++)
            if (map->get(x, y) == 'S') chargerCount++;

    chargers = new Position[chargerCount];
    chargers[0].set(baseX, baseY);

    int k = 1;
    for (int y = 0; y < map->getHeight(); y++)
        for (int x = 0; x < map->getWidth(); x++)
            if (map->get(x, y) == 'S') {
                chargers[k].set(x, y);
                k++;
            }
}

// Incarcare simpla: +25% din baterie maxima pe tick
void Sim::chargeAgent(Agent* a) {
    int add = a->getBatteryMax() / 4;
    int nb = a->getBattery() + add;
    if (nb > a->getBatteryMax()) nb = a->getBatteryMax();
    a->setBattery(nb);
}

// Cauta cea mai apropiata statie (Manhattan) si intoarce distanta
int Sim::nearestCharger(Agent* a, int& outX, int& outY) const {
    Position p = a->getPos();
    int bestD = 100000;
    int bx = baseX, by = baseY;

    for (int i = 0; i < chargerCount; i++) {
        int cx = chargers[i].getX();
        int cy = chargers[i].getY();
        int d = manhattan(p.getX(), p.getY(), cx, cy);
        if (d < bestD) { bestD = d; bx = cx; by = cy; }
    }

    outX = bx;
    outY = by;
    return bestD;
}

// Daca bateria nu ajunge pana la target (cu un buffer), deviem spre o statie
void Sim::chargeDistance(Agent* a) {
    if (strcmp(a->getState(), "DEAD") == 0) return;

    Position p = a->getPos();
    char cell = map->get(p.getX(), p.getY());
    if (isChargingCell(cell)) return;

    if (!a->hasTargetSet()) return;

    int tx = a->getTargetX(), ty = a->getTargetY();
    int dist = manhattan(p.getX(), p.getY(), tx, ty);

    int etaTicks = ceilDiv(dist, a->getSpeed());
    int need = a->getConsumption() * (etaTicks + 3);

    if (a->getBattery() < need) {
        int cx, cy;
        nearestCharger(a, cx, cy);
        a->setTarget(cx, cy);
        a->clearPath();
        a->setState("MOVING");
    }
}

// Spawn + asignare pachete agentilor liberi (via Selector)
void Sim::spawnPackages(int tick) {
    pkgManager->trySpawn(tick, clientCount);

    for (int i = 0; i < pkgManager->getCount(); i++) {
        Package& p = pkgManager->get(i);
        if (!p.isWaiting()) continue;
        if (p.getAgent() != -1) continue;

        Agent* a = selector.pickAgent(tick, p, agents, agentCount, clients, clientCount);
        if (!a) continue;

        p.setAgent(a->getId());
        a->setPackage(i);

        // Primul pas: agentul merge la baza sa "ridice" pachetul
        a->setTarget(baseX, baseY);
        a->clearPath();
        a->setState("MOVING");
    }
}

// Actualizeaza state machine-ul si aplica consum/costuri
void Sim::updateStates(int tick) {
    (void)tick;

    for (int i = 0; i < agentCount; i++) {
        Agent* a = agents[i];
        if (strcmp(a->getState(), "DEAD") == 0) continue;

        Position p = a->getPos();
        char cell = map->get(p.getX(), p.getY());

        if (isChargingCell(cell)) a->setState("CHARGING");

        if (strcmp(a->getState(), "CHARGING") == 0) {
            chargeAgent(a);
            if (a->getBattery() >= a->getBatteryMax()) {
                if (a->hasTargetSet()) a->setState("MOVING");
                else a->setState("IDLE");
            }
        }
        else if (strcmp(a->getState(), "MOVING") == 0) {
            int nb = a->getBattery() - a->getConsumption();   
            if (nb < 0) nb = 0;
            a->setBattery(nb);

            if (a->getBattery() == 0 && !isChargingCell(cell)) {
                a->setState("DEAD");
                if (!a->isDeadCounted()) {
                    profit.addDeadAgent();
                    a->setDeadCounted(1);
                }
            }
        }

        if (strcmp(a->getState(), "DEAD") != 0)
            chargeDistance(a);
    }

    // Cost per tick pentru agentii activi
    for (int i = 0; i < agentCount; i++) {
        const char* st = agents[i]->getState();
        if (strcmp(st, "MOVING") == 0 || strcmp(st, "CHARGING") == 0) {
            profit.addCost(agents[i]->getCost());
            totalCosts += agents[i]->getCost();
        }
    }
}

// Muta agentii pe path; daca nu exista path, il calculeaza cu BFS
void Sim::moveAgents(int tick) {
    (void)tick;

    for (int i = 0; i < agentCount; i++) {
        Agent* a = agents[i];
        if (strcmp(a->getState(), "DEAD") == 0) continue;
        if (strcmp(a->getState(), "MOVING") != 0) continue;
        if (!a->hasTargetSet()) continue;

        Position p = a->getPos();
        int tx = a->getTargetX();
        int ty = a->getTargetY();

        if (p.getX() == tx && p.getY() == ty) continue;

        if (!a->getPath().hasNext()) {
            a->clearPath();
            bfs->compute(a, p.getX(), p.getY(), tx, ty);
        }

        int steps = a->getSpeed();
        while (steps > 0 && a->getPath().hasNext()) {
            int nx, ny;
            a->getPath().peekNext(nx, ny);

            if (!map->inside(nx, ny) || !a->canTraverse(map->get(nx, ny))) {
                a->clearPath();
                break;
            }

            a->setPos(nx, ny);
            a->getPath().advance();
            steps--;
        }
    }
}

// Aplica logica de pickup (la B) si delivery (la D)
void Sim::delivery(int tick) {
    for (int i = 0; i < agentCount; i++) {
        Agent* a = agents[i];
        if (strcmp(a->getState(), "DEAD") == 0) continue;

        int j = a->getPackage();
        if (j < 0) continue;
        if (j >= pkgManager->getCount()) { a->setPackage(-1); continue; }

        Package& p = pkgManager->get(j);

        if (p.isDelivered() || p.isFailed()) { a->setPackage(-1); continue; }

        Position ap = a->getPos();

        if (p.isWaiting()) {
            // Ridicare pachet la baza
            if (ap.getX() == baseX && ap.getY() == baseY) {
                p.setStatus('T');
                p.setPickedTick(tick);

                int ci = p.getClient();
                if (ci >= 0 && ci < clientCount) {
                    Position dp = clients[ci].getPos();
                    a->setTarget(dp.getX(), dp.getY());
                    a->clearPath();
                    a->setState("MOVING");
                }
            } else {
                a->setTarget(baseX, baseY);
                a->clearPath();
                a->setState("MOVING");
            }
        }
        else if (p.isTransit()) {
            // Livrare la client
            int ci = p.getClient();
            if (ci >= 0 && ci < clientCount) {
                Position dp = clients[ci].getPos();
                if (ap.getX() == dp.getX() && ap.getY() == dp.getY()) {
                    p.setStatus('D');
                    p.setDeliveredTick(tick);

                    profit.addReward(p.getReward());
                    totalRewards += p.getReward();

                    if (tick > p.getDueTick()) profit.addLate();

                    a->setPackage(-1);
                    a->clearTarget();
                    a->clearPath();
                    a->setState("IDLE");
                } else {
                    a->setTarget(dp.getX(), dp.getY());
                }
            }
        }
    }
}

// Scrie raportul final in fisier
void Sim::printFinal(int ticks) {
    int deliveredCount = 0;
    for (int i = 0; i < pkgManager->getCount(); i++)
        if (pkgManager->get(i).isDelivered()) deliveredCount++;

    int lateCount = profit.getLate();
    int undeliveredCount = pkgManager->getCount() - deliveredCount;

    // Penalizam toate pachetele ramase nelivrate
    for (int i = 0; i < pkgManager->getCount(); i++) {
        Package& p = pkgManager->get(i);
        if (!p.isDelivered()) profit.addUndelivered();
    }

    int dead = 0;
    for (int i = 0; i < agentCount; i++)
        if (strcmp(agents[i]->getState(), "DEAD") == 0) dead++;

    int penaltyDead = dead * 500;
    int penaltyLate = lateCount * 50;
    int penaltyUndelivered = undeliveredCount * 200;

    Report::write("simulation.txt",
                  ticks,

                  pkgManager->getCount(),
                  deliveredCount,
                  lateCount,
                  undeliveredCount,

                  agentCount,
                  dead,
                  config.drones,
                  config.robots,
                  config.scooters,

                  totalRewards,
                  totalCosts,
                  penaltyDead,
                  penaltyLate,
                  penaltyUndelivered,
                  profit.getTotal());
}

// Bucla principala: tick cu tick
void Sim::run(int ticks) {
    for (int t = 1; t <= ticks; t++) {
        spawnPackages(t);
        updateStates(t);
        moveAgents(t);
        delivery(t);
    }
    printFinal(ticks);
}

// Curata memoria alocata dinamic
Sim::~Sim() {
    for (int i = 0; i < agentCount; i++) delete agents[i];
    delete[] agents;

    if (clients) delete[] clients;
    if (chargers) delete[] chargers;

    delete pkgManager;
    delete bfs;
}
